#pragma once
#include "Chunk.h"
#include <string>

// Loops through the entire chunk and prints every instruction
void disassembleChunk(Chunk* chunk, const std::string& name);

// Prints a single instruction and returns the offset for the next one
int disassembleInstruction(Chunk* chunk, int offset);