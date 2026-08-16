# MLIR Arithmetic DSL Compiler Lab
This personal project builds a complete end-to-end compilation pipeline for a custom arithmetic DSL supporting integer, variable assignment, four arithmetic operations and parentheses.
Main technical practice:

1. Recursive descent lexer & parser to generate AST from DSL source code
2. Define custom MLIR Dialect & Ops via TableGen
3. Traverse AST to generate high-level MLIR IR
4. Dialect Conversion: lower custom dialect to LLVM Dialect
5. Implement canonicalization rewrite patterns for constant folding & redundant op elimination
6. Integrate MLIR JIT to execute expressions and output calculation results
7. CMake build system, auto test scripts & IR dump comparison documents
