#include "../include/VM.h"
#include "../include/Value.h"
#include <iostream>
#include <stdexcept>
#include <variant>

VM::VM() : chunk(nullptr), ip(nullptr) {}

// --- NEW: Bind a C++ function to a CVM++ String Name ---
void VM::defineNative(const std::string& name, NativeFn function) {
    globals[name] = Value(std::in_place_index<3>, function);
}

void VM::push(Value value) { stack.push_back(value); }
Value VM::pop() { Value v = stack.back(); stack.pop_back(); return v; }
Value VM::peek(int distance) { return stack[stack.size() - 1 - distance]; }
uint8_t VM::readByte() { return *ip++; }

InterpretResult VM::interpret(Chunk* targetChunk) {
    chunk = targetChunk;
    ip = chunk->code.data();
    return run();
}

InterpretResult VM::run() {
    while (true) {
        uint8_t instruction = readByte();

        switch (instruction) {
            case OP_CONSTANT: {
                push(chunk->constants[readByte()]);
                break;
            }
            case OP_ADD:
            case OP_SUB:
            case OP_MUL:
            case OP_DIV:
            case OP_LESS:
            case OP_EQUAL: {
                Value right = pop(); Value left = pop();
                if (left.index() == 0 && right.index() == 0) {
                    int64_t a = std::get<0>(left); int64_t b = std::get<0>(right);
                    if (instruction == OP_ADD) push(Value(std::in_place_index<0>, a + b));
                    else if (instruction == OP_SUB) push(Value(std::in_place_index<0>, a - b));
                    else if (instruction == OP_MUL) push(Value(std::in_place_index<0>, a * b));
                    else if (instruction == OP_DIV) push(Value(std::in_place_index<0>, a / b));
                    else if (instruction == OP_LESS) push(Value(std::in_place_index<1>, a < b));
                    else if (instruction == OP_EQUAL) push(Value(std::in_place_index<1>, a == b));
                } else if (instruction == OP_EQUAL && left.index() == 1 && right.index() == 1) {
                    push(Value(std::in_place_index<1>, std::get<1>(left) == std::get<1>(right)));
                } else { return InterpretResult::RUNTIME_ERROR; }
                break;
            }
            case OP_PRINT: {
                Value v = pop();
                if (v.index() == 0) std::cout << std::get<0>(v) << "\n";
                else if (v.index() == 1) std::cout << (std::get<1>(v) ? "true" : "false") << "\n";
                else if (v.index() == 2) std::cout << chunk->strings[std::get<2>(v).poolIndex] << "\n";
                break;
            }
            case OP_DEFINE_GLOBAL: {
                uint8_t id = readByte();
                // Find the name of the variable from the String Pool using its ID
                std::string varName = chunk->strings[std::get<2>(chunk->constants[id]).poolIndex];
                globals[varName] = pop();
                break;
            }
            case OP_GET_GLOBAL: {
                uint8_t id = readByte();
                std::string varName = chunk->strings[std::get<2>(chunk->constants[id]).poolIndex];
                
                if (globals.find(varName) == globals.end()) {
                    std::cerr << "Runtime Error: Undefined variable '" << varName << "'.\n";
                    return InterpretResult::RUNTIME_ERROR;
                }
                push(globals[varName]);
                break;
            }
            // --- NEW: FFI OP_CALL ---
            case OP_CALL: {
                Value callee = pop();
                if (callee.index() == 3) {
                    // It's a C++ function! Execute it and push the result.
                    NativeFn native = std::get<3>(callee);
                    int result = native();
                    push(Value(std::in_place_index<0>, result));
                } else {
                    std::cerr << "Runtime Error: Can only call native functions.\n";
                    return InterpretResult::RUNTIME_ERROR;
                }
                break;
            }
            case OP_INPUT: { int val; std::cout << "? "; std::cin >> val; push(Value(std::in_place_index<0>, val)); break; }
            case OP_JUMP_IF_FALSE: {
                uint8_t offset = readByte(); Value cond = pop();
                bool isFalse = (cond.index() == 1 && !std::get<1>(cond)) || (cond.index() == 0 && std::get<0>(cond) == 0);
                if (isFalse) ip += offset;
                break;
            }
            case OP_JUMP: { ip += readByte(); break; }
            case OP_LOOP: { ip -= readByte(); break; }
            case OP_RETURN: return InterpretResult::OK;
            default: return InterpretResult::RUNTIME_ERROR;
        }
    }
}