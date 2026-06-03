#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include "Value.h"


enum OpCode : uint8_t {
    OP_CONSTANT, OP_ADD, OP_SUB, OP_MUL, OP_DIV,
    OP_EQUAL, OP_LESS,
    OP_PRINT, OP_INPUT,       
    OP_DEFINE_GLOBAL, OP_GET_GLOBAL,
    OP_JUMP_IF_FALSE, OP_JUMP, OP_LOOP, 
    OP_RETURN, OP_CALL
};

struct Chunk {
    std::vector<uint8_t> code;
    std::vector<Value> constants;
    std::vector<std::string> strings; 

    void write(uint8_t byte) { 
        code.push_back(byte); 
    }
    
    int addConstant(Value value) {
        constants.push_back(value);
        return constants.size() - 1;
    }

    int addString(const std::string& text) {
        strings.push_back(text);
        return strings.size() - 1;
    }
};