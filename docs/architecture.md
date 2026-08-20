# Architecture

```text
DSL source
  -> Lexer
  -> Parser / AST
  -> MLIR custom dialect
  -> MLIR lowering
  -> LLVM dialect / JIT
```

## Planned Pass Pipeline

1. Parse DSL into AST
2. Build custom MLIR IR
3. Run canonicalization / constant folding
4. Lower to LLVM dialect
5. Execute through JIT

