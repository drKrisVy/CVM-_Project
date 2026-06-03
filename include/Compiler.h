#pragma once
#include "AST.h"
#include "Chunk.h"
#include <vector>
#include <memory>
#include <string>
#include <unordered_map>

class Compiler {
public:
    Compiler();
    
    // Takes the AST from the Parser and returns raw Bytecode
    Chunk* compile(const std::vector<std::unique_ptr<Stmt>>& statements);

private:
    Chunk* compilingChunk;
    
    // Maps variable names to a fast integer ID
    std::unordered_map<std::string, uint8_t> globals;
    uint8_t getGlobalId(const std::string& name);

    void compileStatement(const Stmt* stmt);
    void compileExpression(const Expr* expr);
    
    void emitByte(uint8_t byte);
    void emitBytes(uint8_t byte1, uint8_t byte2);
    
    int emitJump(uint8_t instruction);
    void patchJump(int offset);
};