#include "../include/Compiler.h"
#include "../include/Value.h" 
#include <iostream>

Compiler::Compiler() : compilingChunk(nullptr) {}

Chunk* Compiler::compile(const std::vector<std::unique_ptr<Stmt>>& statements) {
    compilingChunk = new Chunk(); 
    
    for (const auto& stmt : statements) {
        compileStatement(stmt.get());
    }
    
    emitByte(OP_RETURN); // Tell the VM to stop at the end
    return compilingChunk;
}

void Compiler::emitByte(uint8_t byte) {
    compilingChunk->write(byte);
}

void Compiler::emitBytes(uint8_t byte1, uint8_t byte2) {
    emitByte(byte1);
    emitByte(byte2);
}

// --- Use the String Pool for Late Binding ---
uint8_t Compiler::getGlobalId(const std::string& name) {
    // 1. Add the variable's name to the String Pool
    size_t poolIndex = compilingChunk->addString(name);
    
    // 2. Wrap it in a StringId
    StringId strId{poolIndex};
    
    // 3. Add it to the constants array and return THAT index!
    return compilingChunk->addConstant(Value(std::in_place_index<2>, strId));
}

void Compiler::compileStatement(const Stmt* stmt) {
    if (auto printStmt = dynamic_cast<const PrintStmt*>(stmt)) {
        compileExpression(printStmt->expression.get());
        emitByte(OP_PRINT);
    } 
    else if (auto letStmt = dynamic_cast<const LetStmt*>(stmt)) {
        compileExpression(letStmt->initializer.get());
        uint8_t id = getGlobalId(letStmt->name.lexeme);
        emitBytes(OP_DEFINE_GLOBAL, id);
    }
    else if (auto blockStmt = dynamic_cast<const BlockStmt*>(stmt)) {
        for (const auto& innerStmt : blockStmt->statements) compileStatement(innerStmt.get());
    }
    else if (auto ifStmt = dynamic_cast<const IfStmt*>(stmt)) {
        compileExpression(ifStmt->condition.get());
        int thenJump = emitJump(OP_JUMP_IF_FALSE);
        
        compileStatement(ifStmt->thenBranch.get());
        
        int elseJump = emitJump(OP_JUMP);
        patchJump(thenJump);
        
        if (ifStmt->elseBranch) compileStatement(ifStmt->elseBranch.get());
        patchJump(elseJump);
    }
    else if (auto whileStmt = dynamic_cast<const WhileStmt*>(stmt)) {
        int loopStart = compilingChunk->code.size();
        compileExpression(whileStmt->condition.get());
        int exitJump = emitJump(OP_JUMP_IF_FALSE);
        
        compileStatement(whileStmt->body.get());
        
        emitByte(OP_LOOP);
        int jumpBack = compilingChunk->code.size() + 1 - loopStart; 
        emitByte(static_cast<uint8_t>(jumpBack));
        
        patchJump(exitJump);
    }
}

void Compiler::compileExpression(const Expr* expr) {
    if (auto literal = dynamic_cast<const LiteralExpr*>(expr)) {
       if (literal->value.type == TokenType::NUMBER) {
            // --- 64-Bit Upgrade ---
            int64_t val = std::stoll(literal->value.lexeme);
            int index = compilingChunk->addConstant(Value(std::in_place_index<0>, val)); 
            emitBytes(OP_CONSTANT, index);
        } else if (literal->value.type == TokenType::TRUE_LITERAL) {
            int index = compilingChunk->addConstant(Value(std::in_place_index<1>, true));
            emitBytes(OP_CONSTANT, index);
        } else if (literal->value.type == TokenType::FALSE_LITERAL) {
            int index = compilingChunk->addConstant(Value(std::in_place_index<1>, false));
            emitBytes(OP_CONSTANT, index);
        } 
        else if (literal->value.type == TokenType::STRING) {
            // Strip the quotes from the lexeme ("Hello" -> Hello)
            std::string text = literal->value.lexeme.substr(1, literal->value.lexeme.length() - 2);
            
            // Push the text to the string pool and get its index
            size_t poolIndex = compilingChunk->addString(text);
            
            // Wrap the index in our StringId struct
            StringId strId{poolIndex};
            
            // Safely create the Value variant using index 2, and add it to constants
            int index = compilingChunk->addConstant(Value(std::in_place_index<2>, strId));
            
            emitBytes(OP_CONSTANT, index);
        }
    }
    else if (auto binary = dynamic_cast<const BinaryExpr*>(expr)) {
        
        // --- CONSTANT FOLDING OPTIMIZATION ---
        auto leftLit = dynamic_cast<const LiteralExpr*>(binary->left.get());
        auto rightLit = dynamic_cast<const LiteralExpr*>(binary->right.get());

        if (leftLit && rightLit && 
            leftLit->value.type == TokenType::NUMBER && 
            rightLit->value.type == TokenType::NUMBER) {
            
            int64_t leftVal = std::stoll(leftLit->value.lexeme);
            int64_t rightVal = std::stoll(rightLit->value.lexeme);
            int64_t result = 0;
            bool folded = true;

            switch (binary->op.type) {
                case TokenType::PLUS: result = leftVal + rightVal; break;
                case TokenType::MINUS: result = leftVal - rightVal; break;
                case TokenType::STAR: result = leftVal * rightVal; break;
                case TokenType::SLASH: 
                    if (rightVal != 0) result = leftVal / rightVal; 
                    else folded = false; // Don't fold divide-by-zero, let VM catch it
                    break;
                default: 
                    folded = false; 
                    break;
            }

            if (folded) {
                int index = compilingChunk->addConstant(Value(std::in_place_index<0>, result));
                emitBytes(OP_CONSTANT, index);
                return; // Skip normal compilation!
            }
        }

        // --- NORMAL COMPILATION ---
        compileExpression(binary->left.get());
        compileExpression(binary->right.get());
        
        switch (binary->op.type) {
            case TokenType::PLUS: emitByte(OP_ADD); break;
            case TokenType::MINUS: emitByte(OP_SUB); break;
            case TokenType::STAR: emitByte(OP_MUL); break;
            case TokenType::SLASH: emitByte(OP_DIV); break;
            case TokenType::EQUAL_EQUAL: emitByte(OP_EQUAL); break;
            case TokenType::LESS: emitByte(OP_LESS); break;
            default: break;
        }
    }
    else if (auto varExpr = dynamic_cast<const VariableExpr*>(expr)) {
        uint8_t id = getGlobalId(varExpr->name.lexeme);
        emitBytes(OP_GET_GLOBAL, id);
    }
    else if (auto inputExpr = dynamic_cast<const InputExpr*>(expr)) {
        emitByte(OP_INPUT);
    }
    else if (auto callExpr = dynamic_cast<const CallExpr*>(expr)) {
        compileExpression(callExpr->callee.get());
        emitByte(OP_CALL);
    }
}

int Compiler::emitJump(uint8_t instruction) {
    emitByte(instruction);
    emitByte(0xff); 
    return compilingChunk->code.size() - 1;
}

void Compiler::patchJump(int offset) {
    int jump = compilingChunk->code.size() - 1 - offset;
    compilingChunk->code[offset] = static_cast<uint8_t>(jump);
}