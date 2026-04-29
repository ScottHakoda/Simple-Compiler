# Simple C-Like Compiler/Interpreter

## Overview
This project is a small compiler/interpreter for a simplified C-like language. It supports:

- void main() programs
- integer variable declarations
- arithmetic expressions
- assignment, +=, -=
- cout output with endl
- relational operators and logical &&, ||
- if statements and while loops

The compiler scans input source from code.txt, builds a parse tree, interprets it, then generates and executes x86-64 machine code.

## Installation

Prerequsites: C++ compiler installed such as g++

Clone The repository: 

    git clone https://github.com/ScottHakoda/Simple-Compiler.git
    cd Simple-Compiler

Compile the project:

    g++ Instructions.cpp Node.cpp Parser.cpp Scanner.cpp StateMachine.cpp Symbol.cpp Token.cpp main.cpp -o compiler

## Usage
- Edit code.txt with your source program
- run the compiled program:

    ./compiler

- The program will:
    - parse code.txt
    - interpret the parse tree
    - generate machine code
    - execute the generated code

## Features
- Lexical scanning with token recognition
- Recursive-descent parser for program structure
- AST nodes for statements and expressions
- Interpreter for immediate execution
- Machine code generation for x86-64
- Support for:
    - int declarations
    - variable assignment
    - arithmetic: +, -, *, /, %
    - compound assignment: +=, -=
    - comparisons: <, <=, >, >=, ==, !=
    - logical operators: &&, ||
    - cout << <expr> << endl
    - if and while control flow