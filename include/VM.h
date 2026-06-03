#pragma once
#include "Chunk.h"
#include "Value.h"
#include <vector>
#include <unordered_map>
#include <string> 

enum class InterpretResult {
    OK,
    COMPILE_ERROR,
    RUNTIME_ERROR
};

class VM {
public:
    VM();
    
    // --- NEW: FFI Native Injection ---
    void defineNative(const std::string& name, NativeFn function);
    
    InterpretResult interpret(Chunk* chunk);

private:
    Chunk* chunk;
    uint8_t* ip; 
    
    std::vector<Value> stack;
    
    // --- UPGRADE: Look up variables by their String name, not an ID! ---
    std::unordered_map<std::string, Value> globals;

    void push(Value value);
    Value pop();
    Value peek(int distance);

    InterpretResult run();
    uint8_t readByte();
};