# Dialect Design

## 当前阶段目标

| 项目 | 状态 | 说明 |
|---|---|---|
| Dialect 命名空间 | 已定义 | `arithdsl` |
| 核心算术 op | 已定义 | `constant / add / sub / mul / div` |
| Op 约束 | 已补齐 | 二元算术 op 使用 `SameOperandsAndResultType` |
| 打印格式 | 已补齐 | 每个 op 都有明确 `assemblyFormat` |
| 自定义类型 | 暂未启用 | 当前直接复用内建 `i64` |
| 自定义属性 | 暂未启用 | 当前直接复用内建 `I64Attr` |

## 为什么先这样设计

| 决策 | 原因 |
|---|---|
| 先只建模最核心的算术语义 | 保证 dialect 语义边界清楚，不一开始就引入过多工程噪声 |
| 复用内建 `i64` 和 `I64Attr` | 当前 DSL 语言能力很小，没有必要为了“像 MLIR”而强造自定义 type/attr |
| 给二元 op 统一抽象基类 | 后续加 verifier、fold、canonicalization 时更容易统一推进 |

## 当前 op 语义

| Op | 输入 | 输出 | 语义 |
|---|---|---|---|
| `arithdsl.constant` | `I64Attr value` | `i64` | DSL 层整数字面量 |
| `arithdsl.add` | `i64, i64` | `i64` | 加法 |
| `arithdsl.sub` | `i64, i64` | `i64` | 减法 |
| `arithdsl.mul` | `i64, i64` | `i64` | 乘法 |
| `arithdsl.div` | `i64, i64` | `i64` | 带符号整数除法 |

## 当前没有直接接成运行时 MLIR dialect 的原因

| 原因 | 说明 |
|---|---|
| 本地 MLIR 运行时库不完整 | 当前工具链缺少 `MLIRIR.lib`，导致真实链接失败 |
| 项目主目标是面试可展示 | 先保证前端、优化、IR、执行链路稳定 |
| TableGen 定义层仍然有价值 | 即使暂时不链接运行时，也能清楚展示方言建模思路 |

## 下一步怎么接

| 顺序 | 工作 |
|---|---|
| 1 | 补全 `mlir-tblgen` 和 `MLIRIR.lib` 所需工具链 |
| 2 | 打开 `MLIR_DSL_ENABLE_TABLEGEN`，生成 op/dialect 头与实现 |
| 3 | 把当前文本 `emitHighLevelIR` 改成真实 `Operation` 构造 |
| 4 | 用标准 `arith` / `func` 方言做 lowering |
| 5 | 再继续接 LLVM Dialect 或 ExecutionEngine |

## 面试时怎么讲

推荐说法：

“我没有把 dialect 只停留在口头概念上，而是把 `arithdsl` 的 TableGen 定义补成了有语义约束和打印格式的正规方言设计。当前因为本地 MLIR 运行时库不完整，所以还没把这层 fully linked 到真实 `MLIRContext` 和 operation 构造，但定义层、扩展点和后续接线顺序已经完整规划好了。”
