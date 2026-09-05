# Final Report

**项目名称**：基于四则表达式 DSL 的 MLIR 编译实验  
**报告日期**：2026-09-03  
**项目定位**：个人编译器实验项目，面向简历展示与面试讲解

## 1. 项目目标

本项目的目标不是只做一个表达式解析器，而是完成一条可展示、可验证、可讲清楚的编译器链路：

`DSL Text -> Lexer -> Parser(AST) -> AST Passes -> High-Level IR -> Lowered IR -> Interpreter`

项目重点放在以下四件事：

| 目标 | 说明 |
|---|---|
| 前端闭环 | 支持整数、变量赋值、四则运算、括号，并能正确构建 AST |
| 优化闭环 | 在 AST 层完成常量折叠、常量传播、无用赋值删除 |
| IR 闭环 | 输出两层结构化 IR，分别模拟高层 dialect 与 lowered 方言 |
| 运行闭环 | 用解释器执行优化后程序，并输出结果与符号表 |

## 2. 已完成内容

| 模块 | 完成度 | 说明 |
|---|---|---|
| Lexer | 已完成 | 识别数字、标识符、运算符、括号、换行等 token |
| Parser | 已完成 | 递归下降解析，保证运算优先级和括号优先级正确 |
| AST | 已完成 | 实现程序、语句、整数、变量、二元表达式等节点 |
| AST Printer | 已完成 | 可打印结构化 AST，便于调试与演示 |
| AST Passes | 已完成 | 常量折叠、常量传播、死赋值删除 |
| High-Level IR | 已完成 | 以 `arithdsl.*` 风格输出结构化 IR |
| Lowered IR | 已完成 | 以 `func.func + arith.*` 风格输出结构化 IR |
| Interpreter | 已完成 | 支持 DSL 程序解释执行 |
| CLI | 已完成 | 支持 `--emit-ast`、`--emit-ir`、`--stats`、`--benchmark`、`--run` 等模式 |
| 测试 | 已完成 | `ctest` 通过，包含多个 smoke test |
| 文档 | 已完成 | README、架构说明、dialect 设计、踩坑、面试稿、Q&A |
| Dialect 建模 | 已完成到设计层 | 已补齐 TableGen 设计与 op 语义，但未接通完整运行时 MLIR 链路 |

## 3. 量化结果

本项目已经提供可复现的量化数据，样例为 `test/inputs/benchmark_hot.dsl`。

| 指标 | 原始 | 优化后 | 提升 |
|---|---:|---:|---:|
| 语句数 | 10 | 1 | -90.0% |
| 整数字面量节点 | 12 | 1 | -91.7% |
| 变量引用节点 | 11 | 0 | -100.0% |
| 二元表达式节点 | 13 | 0 | -100.0% |
| High-Level IR 操作数 | 25 | 1 | -96.0% |
| Lowered IR 操作数 | 25 | 1 | -96.0% |

重复执行 `100000` 次的 benchmark 结果：

| 项目 | 结果 |
|---|---:|
| 原始执行时间 | `4,809,685 us` |
| 优化后执行时间 | `614,772 us` |
| 加速比 | `7.82x` |
| 时间节省 | `87.22%` |
| 优化前后返回值 | 一致，均为 `11085` |

## 4. 工程实现

| 工程点 | 当前状态 |
|---|---|
| CMake 构建 | 已完成，可在 Visual Studio Developer Command Prompt 下构建 |
| 测试接线 | 已完成，`ctest --test-dir build --output-on-failure` 通过 |
| driver 分层 | 已完成，`src/arithdsl/Main/` 已抽出编译驱动 |
| 目录组织 | 已完成，`src/`、`include/`、`docs/`、`test/` 结构清晰 |
| 可复现样例 | 已完成，提供多个 `.dsl` 输入样例 |

## 5. 设计取舍

| 取舍 | 原因 |
|---|---|
| 先做 AST 层优化 | 语义最稳定，最容易验证，适合面试前快速闭环 |
| 先做结构化文本 IR | 便于解释 compiler pipeline，也方便后续迁移到真实 MLIR op 构造 |
| 保留 dialect/td 设计 | 为后续真正接入 TableGen、MLIR lowering 留接口 |
| 暂不强行接完整 MLIR runtime | 当前工具链缺少 `MLIRIR.lib`，强接会把主流程卡死 |

## 6. 当前边界

| 边界 | 说明 |
|---|---|
| 一元负号 | 暂未实现 |
| 浮点数 | 暂未实现 |
| 作用域 | 暂未实现 |
| 真正的 MLIR 运行时链接 | 未完成，受本地工具链限制 |
| 真正 LLVM Dialect lowering | 未完成，后续仍可推进 |

这些边界不影响当前项目作为简历项目和面试项目使用，但需要在面试时如实说明。

## 7. 面试表达建议

| 问题 | 推荐说法 |
|---|---|
| 你这个项目完成到什么程度了 | 我已经完成了 DSL 前端、AST 优化、两层 IR、解释执行和量化 benchmark，当前是一个可运行、可展示、可讲清楚的小型编译器实验。 |
| 你这里是不是完整 MLIR-JIT | 不是完整的真实 MLIR JIT 链路；当前重点是工程闭环和编译器分层，真实 TableGen 和 runtime 接线已经预留。 |
| 你最大的亮点是什么 | 我能把一个小语言从解析、优化、IR 到执行完整串起来，并且拿出实测的结构压缩和加速数据。 |

## 8. 可复现说明

| 步骤 | 命令 |
|---|---|
| 配置 | `cmake -S . -B build -G Ninja -DLLVM_DIR=... -DMLIR_DIR=...` |
| 构建 | `cmake --build build --target arithdslc -- -j1` |
| 测试 | `ctest --test-dir build --output-on-failure` |
| 运行样例 | `build\\tools\\arithdslc\\arithdslc.exe test\\inputs\\input1.dsl` |
| 量化分析 | `build\\tools\\arithdslc\\arithdslc.exe --stats --benchmark 100000 test\\inputs\\benchmark_hot.dsl` |

## 9. 最终结论

本项目已经达到“可投简历、可做面试、可展示成果”的状态。  
如果按你原始计划里的“完整 MLIR -> LLVM JIT”严格定义，还差最后一段真实 runtime 链路；但如果按当前面试目标衡量，项目已经足够成熟，可以提交 GitHub 并开始重点准备面试。
