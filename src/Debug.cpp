#include "../include/Debug.h"
#include <iostream>
#include <iomanip>
#include <variant>

static int simpleInstruction(const std::string& name, int offset) {
    std::cout << name << "\n";
    return offset + 1;
}

static int byteInstruction(const std::string& name, Chunk* chunk, int offset) {
    uint8_t slot = chunk->code[offset + 1];
    std::cout << std::left << std::setw(16) << name << " " 
              << std::right << std::setw(4) << (int)slot << "\n";
    return offset + 2;
}

static int constantInstruction(const std::string& name, Chunk* chunk, int offset) {
    uint8_t constant = chunk->code[offset + 1];
    std::cout << std::left << std::setw(16) << name << " " 
              << std::right << std::setw(4) << (int)constant << " '";
    
    Value val = chunk->constants[constant];
    
    if (val.index() == 0) {
        std::cout << std::get<0>(val);
    } else if (val.index() == 1) {
        std::cout << (std::get<1>(val) ? "true" : "false");
    } else if (val.index() == 2) {
        // --- NEW: FETCH FROM STRING POOL ---
        StringId strId = std::get<2>(val);
        std::cout << chunk->strings[strId.poolIndex]; 
    }
    
    std::cout << "'\n";
    return offset + 2;
}

void disassembleChunk(Chunk* chunk, const std::string& name) {
    std::cout << "== " << name << " ==\n";
    for (int offset = 0; offset < chunk->code.size(); ) {
        offset = disassembleInstruction(chunk, offset);
    }
    std::cout << "==========" << std::string(name.length(), '=') << "==\n\n";
}

int disassembleInstruction(Chunk* chunk, int offset) {
    std::cout << std::setfill('0') << std::setw(4) << offset << std::setfill(' ') << " ";

    uint8_t instruction = chunk->code[offset];
    switch (instruction) {
        case OP_CONSTANT:      return constantInstruction("OP_CONSTANT", chunk, offset);
        case OP_ADD:           return simpleInstruction("OP_ADD", offset);
        case OP_SUB:           return simpleInstruction("OP_SUB", offset);
        case OP_MUL:           return simpleInstruction("OP_MUL", offset);
        case OP_DIV:           return simpleInstruction("OP_DIV", offset);
        case OP_EQUAL:         return simpleInstruction("OP_EQUAL", offset);
        case OP_LESS:          return simpleInstruction("OP_LESS", offset);
        case OP_PRINT:         return simpleInstruction("OP_PRINT", offset);
        case OP_INPUT:         return simpleInstruction("OP_INPUT", offset);
        case OP_RETURN:        return simpleInstruction("OP_RETURN", offset);
        case OP_DEFINE_GLOBAL: return byteInstruction("OP_DEFINE_GLOBAL", chunk, offset);
        case OP_GET_GLOBAL:    return byteInstruction("OP_GET_GLOBAL", chunk, offset);
        case OP_JUMP:          return byteInstruction("OP_JUMP", chunk, offset);
        case OP_JUMP_IF_FALSE: return byteInstruction("OP_JUMP_IF_FALSE", chunk, offset);
        case OP_LOOP:          return byteInstruction("OP_LOOP", chunk, offset);
        case OP_CALL:          return simpleInstruction("OP_CALL", offset);
        default:
            std::cout << "Unknown opcode " << (int)instruction << "\n";
            return offset + 1;
    }
}