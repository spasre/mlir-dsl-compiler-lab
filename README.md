# MLIR DSL Compiler Lab

这是一个面向面试展示的小型编译器项目，围绕一个四则表达式 DSL 构建出完整的前端与 IR 演示链路：

`DSL Text -> Lexer -> Parser(AST) -> AST Passes -> High-Level IR -> Lowered IR -> Interpreter`

截至 **2026-08-31**，项目已经具备以下能力：

- 支持整数、变量赋值、四则运算、括号
- 支持词法分析、递归下降语法分析、AST 构建
- 支持 AST 级常量折叠、常量传播、无用赋值删除
- 支持输出高层 `arithdsl` 风格 IR
- 支持输出 lowered `func + arith` 风格 IR
- 支持通过内置解释器执行 DSL 程序并输出结果

## 快速开始

### 1. 配置要求

- Windows
- Visual Studio Build Tools
- CMake
- Ninja
- LLVM / MLIR CMake 包

说明：

- 当前仓库默认 `find_package(LLVM)` 与 `find_package(MLIR)`
- 自定义 dialect 的 TableGen 生成目前通过 `MLIR_DSL_ENABLE_TABLEGEN` 控制，默认关闭
- 这是为了避免不完整的本地 `mlir-tblgen` 环境阻塞主流程演示

### 2. 构建

建议在 Visual Studio Developer Command Prompt 中执行：

```powershell
cmake -S . -B build -G Ninja ^
  -DLLVM_DIR=D:\rust\Chinese-Resume-in-Typst-main\toolchains\mlir-build\lib\cmake\llvm ^
  -DMLIR_DIR=D:\rust\Chinese-Resume-in-Typst-main\toolchains\mlir-build\lib\cmake\mlir

cmake --build build --target arithdslc -- -j1
```

如果直接在普通 PowerShell 中构建，MSVC 可能找不到标准库头文件。

### 3. 运行

```powershell
build\tools\arithdslc\arithdslc.exe test\inputs\input1.dsl
```

默认会输出：

- 原始 AST
- 优化后 AST
- High-Level IR
- Lowered IR
- 解释执行结果

也可以单独指定阶段：

```powershell
arithdslc.exe --emit-ast input.dsl
arithdslc.exe --emit-opt-ast input.dsl
arithdslc.exe --emit-ir input.dsl
arithdslc.exe --emit-lowered input.dsl
arithdslc.exe --stats input.dsl
arithdslc.exe --benchmark 100000 input.dsl
arithdslc.exe --run input.dsl
arithdslc.exe --all input.dsl
```

## 项目结构

- `dialect/`: 自定义 dialect 的 TableGen 建模文件
- `include/arithdsl/AST`: AST 节点与打印接口
- `include/arithdsl/Lexer`: 词法分析接口
- `include/arithdsl/Parser`: 语法分析接口
- `include/arithdsl/Passes`: AST 优化 Pass 接口
- `include/arithdsl/Lowering`: IR 发射与执行接口
- `src/arithdsl/AST`: AST 实现
- `src/arithdsl/Lexer`: Lexer 实现
- `src/arithdsl/Parser`: Parser 实现
- `src/arithdsl/Passes`: 常量折叠、传播与死赋值删除
- `src/arithdsl/Lowering`: 高层 IR、Lowered IR、解释执行
- `tools/arithdslc`: 命令行入口
- `test/inputs`: DSL 输入样例
- `docs/`: 架构说明、IR 示例、面试文档

## 当前实现重点

### 1. AST 前端

- `Lexer` 负责切分 token 并保留行列号
- `Parser` 使用递归下降实现优先级正确的表达式解析
- `ASTPrinter` 用于调试和阶段性展示

### 2. Pass 设计

当前 Pass 运行在 AST 上，而不是 MLIR 上：

- 常量折叠：例如 `10 + 20 * 5 -> 110`
- 常量传播：例如 `b = a - 15` 中若 `a` 已知为常量，则直接替换
- 无用赋值删除：若某次赋值不会再被使用，则在最终 AST 中删除

### 3. IR 展示策略

为了保证项目在面试前具备稳定的可演示性，当前 IR 展示采取两层输出：

- High-Level IR：模拟自定义 `arithdsl` dialect 的表达式风格
- Lowered IR：展示向 `func.func + arith.*` 风格 IR 的 lowering 结果

这让你可以完整讲清楚：

- 源语言怎么建模
- 优化发生在哪一层
- SSA 风格 IR 如何生成
- 为什么后续可继续接真正的 MLIR Dialect / LLVM Dialect

## 测试

```powershell
ctest --test-dir build --output-on-failure
```

当前提供了两个 smoke test：

- `test/inputs/input1.dsl`
- `test/inputs/input2.dsl`

## 文档导航

- `docs/architecture.md`: 编译链路与模块职责
- `docs/ir_high_level.txt`: 高层 IR 示例
- `docs/ir_lowered.txt`: Lowered IR 示例
- `docs/opt_ir_compare.txt`: 优化前后对比说明
- `docs/dialect_design.md`: 自定义 dialect 的建模设计与后续接线计划
- `docs/parser_debug.md`: Parser 调试与边界说明
- `docs/trap_notes.md`: 构建、运行与面试表述陷阱
- `docs/interview_guide.md`: 面试专用讲解稿与高频问答
- `docs/interview_qa.md`: 面试追问题库与量化回答模板
- `docs/final_report.md`: 最终项目报告与 GitHub 提交说明

## 后续可扩展方向

- 打开 `MLIR_DSL_ENABLE_TABLEGEN`，接回完整自定义 dialect 生成链
- 将 AST Pass 迁移到真正的 MLIR Pass
- 增加符号表作用域
- 增加浮点数、负号、一元表达式
- 增加真正的 LLVM Dialect lowering 与 JIT

## 面试建议

这个项目最适合强调以下三个点：

1. 你不是只停留在“写个 parser”，而是做了完整的小型编译管线。
2. 你理解了“源语言 AST 优化”和“IR lowering”这两个分层概念。
3. 你知道如何在工程受限时做取舍，先交付稳定可演示版本，再逐步接入真正的 MLIR TableGen 与 JIT。
