# CVM++ 🚀
**A Custom Stack-Based Bytecode Virtual Machine & Compiler built in C++17.**

CVM++ is a from-scratch scripting language and runtime engine. It features a complete pipeline from raw source text to executed bytecode, including a hand-rolled lexer, recursive-descent parser, AST generator, single-pass compiler, and a high-performance stack-based virtual machine.

## 🛠️ Core Architecture & Features
* **Full Compilation Pipeline:** Translates raw strings into an Abstract Syntax Tree (AST), which is compiled into a custom 16-opcode instruction set.
* **Custom ISA (Instruction Set Architecture):** Supports arithmetic, boolean logic, conditionals, `while` loops, global variables, string literals, and native C++ Foreign Function Interface (FFI) bindings.
* **String-Pool Memory Management:** Implements an intern pool for memory-safe text allocation and late-binding variable resolution, bypassing traditional garbage collection overhead.
* **64-Bit Arithmetic Engine:** Natively processes 64-bit integers, supporting computations well beyond the 32-bit (2.1B) integer limit without memory overflow.

## ⚡ Compiler Optimizations
**AST-Level Constant Folding**
The CVM++ compiler analyzes the AST during the compilation phase to detect static mathematical expressions (e.g., `10 * 10 * 10`). It pre-evaluates these expressions at compile-time and emits a single `OP_CONSTANT` instruction, significantly reducing opcode dispatch overhead at runtime. 

## 📊 Profiling & Benchmarking
CVM++ includes a custom **Bytecode Disassembler** and a high-resolution file-runner for runtime performance profiling. 

During 1M-iteration loop workloads benchmarked against CPython, the disassembler was used to isolate execution bottlenecks, successfully identifying repeated string hash-table lookups (Late Binding) as the primary execution ceiling (achieving ~1724ms execution times on heavy workloads).

## 💻 Language Syntax
CVM++ supports dynamic typing, loop structures, and standard arithmetic.

```javascript
// Example: CVM++ Benchmark Loop
let i = 0;
let sum = 0;

while (i < 1000000) {
    // The Compiler folds this math before the VM runs!
    let heavy_math = 10 * 10 * 10 * 10 * 10; 
    
    let sum = sum + i;
    let i = i + 1;
}

print "Final Sum:";
print sum;
