# MLIR DSL Compiler Lab

这是一个基于四则表达式 DSL 的最小 MLIR 编译实验项目，目标是实现一条可运行、可调试、可复现的端到端编译链路：

`DSL Text -> Lexer -> Parser(AST) -> MLIR Dialect -> LLVM Dialect -> JIT`

## 当前目标

- 支持整数、变量赋值、四则运算、括号
- 实现自定义 MLIR Dialect
- 完成 AST 到 MLIR 的映射
- 完成 Lowering 到 LLVM Dialect
- 增加常量折叠与冗余运算消除

## 目录说明

- `cmake/`: 项目级 CMake 辅助文件
- `dialect/`: 自定义 Dialect 的 TableGen 定义
- `include/`: 公共头文件
- `lib/`: 核心实现
- `tools/`: 命令行工具入口
- `test/`: 测试样例与测试入口
- `docs/`: 设计文档、IR 示例、踩坑记录
- `scripts/`: 构建与测试脚本

## 构建状态

当前仓库已完成骨架搭建，后续将逐步补齐：

1. Lexer / Parser / AST
2. Dialect 定义与 IR 生成
3. Lowering 与优化 Pass
4. 测试、文档和示例

