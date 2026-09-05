# Trap Notes

## 构建陷阱

| 问题 | 现象 | 处理方式 |
|---|---|---|
| 没有进入 VS 开发者环境 | `cmake --build` 时找不到标准头文件或 MSVC 环境变量不完整 | 通过 `VsDevCmd.bat` 启动后再构建 |
| 本地 `mlir-tblgen` 环境不完整 | 打开自定义 dialect 生成链后构建失败 | 顶层 `MLIR_DSL_ENABLE_TABLEGEN` 默认关闭 |
| `MLIR_DIR` / `LLVM_DIR` 指错 | `find_package(MLIR)` 或 `find_package(LLVM)` 失败 | 明确传入本地可用的 CMake 包路径 |

## 设计陷阱

| 问题 | 风险 | 当前处理 |
|---|---|---|
| 一开始就追完整 MLIR Dialect + JIT | 工程量大、环境依赖重、面试前不稳定 | 先交付 AST + 文本 IR + 解释执行闭环 |
| 只做 parser 不做后续阶段 | 项目展示深度不够 | 增加优化、IR、执行结果 |
| 优化和执行混在一起 | 难以讲清楚编译器分层 | 将优化、IR 发射、执行明确分模块 |

## 运行时陷阱

| 问题 | 当前行为 |
|---|---|
| 使用未定义变量 | 抛出 `use of undefined variable` 诊断 |
| 除零 | 在常量折叠或执行时抛出 `division by zero` 诊断 |
| 多输入文件 | CLI 明确拒绝，避免语义复杂化 |

## 面试时不要踩的坑

| 不要说法 | 更稳妥的说法 |
|---|---|
| “我已经完整实现了 MLIR 自定义 dialect” | “我先把编译链路做通，并用文本 IR 模拟 dialect 语义，保留了后续接入 TableGen 的结构” |
| “我这个就是 LLVM 后端了” | “现在是 lowered IR 展示 + 内置解释器执行，真正 LLVM lowering 是下一阶段扩展点” |
| “这个项目已经很完整，没有问题” | “这个版本优先保证语义闭环和面试可展示性，后续还可以把 pass 和 lowering 继续下沉到真实 MLIR” |
