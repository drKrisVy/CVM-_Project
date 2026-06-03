#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <chrono> 
#include "../include/Lexer.h"
#include "../include/Parser.h"
#include "../include/Compiler.h"
#include "../include/VM.h"
#include "../include/Debug.h" 

int clockNative() {
    auto now = std::chrono::high_resolution_clock::now().time_since_epoch();
    return std::chrono::duration_cast<std::chrono::seconds>(now).count();
}

void runLine(const std::string& line, Compiler& compiler, VM& vm, bool disassemble = false) {
    try {
        Lexer lexer(line);
        std::vector<Token> tokens = lexer.scanTokens();
        Parser parser(tokens);
        auto ast = parser.parse();
        Chunk* chunk = compiler.compile(ast);
        if (disassemble) disassembleChunk(chunk, "CVM++ Bytecode");
        vm.interpret(chunk);
        delete chunk; 
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}

void runFile(const std::string& path, Compiler& compiler, VM& vm, bool disassemble = false) {
    std::ifstream file(path);
    if (!file.is_open()) return;
    std::stringstream buffer;
    buffer << file.rdbuf();
    
    // --- NEW: THE STOPWATCH ---
    auto start = std::chrono::high_resolution_clock::now();
    
    runLine(buffer.str(), compiler, vm, disassemble); 
    
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    
    std::cout << "\n=====================================\n";
    std::cout << "[CVM++ Execution Time: " << ms << " ms]\n";
    std::cout << "=====================================\n";
}

int main(int argc, char* argv[]) {
    Compiler compiler; 
    VM vm;
    vm.defineNative("clock", clockNative);
    
    bool disassemble = false;
    std::string filePath = "";

    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "--disassemble") disassemble = true;
        else filePath = argv[i];
    }

    if (!filePath.empty()) runFile(filePath, compiler, vm, disassemble);
    else {
        std::cout << "CVM++ REPL v1.0\n";
        std::string line;
        while (true) {
            std::cout << "> ";
            if (!std::getline(std::cin, line) || line == "exit") break;
            runLine(line, compiler, vm, disassemble); 
        }
    }
    return 0;
}