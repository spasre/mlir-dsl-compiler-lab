# Architecture

## 当前落地架构

```text
DSL source
  -> Lexer
  -> Parser / AST
  -> AST Passes
      - constant folding
      - constant propagation
      - dead assignment elimination
  -> High-Level IR emitter
  -> Lowered IR emitter
  -> Interpreter execution
```

## 模块职责

| 模块 | 作用 |
|---|---|
| `Lexer` | 将源码切分为 token，并记录 `line/column` |
| `Parser` | 使用递归下降构建 AST，保证运算符优先级正确 |
| `AST` | 统一表示程序、赋值语句、变量、常量与二元表达式 |
| `Passes` | 在 AST 层做轻量优化，减少后续 IR 冗余 |
| `High-Level IR` | 用 `arithdsl.*` 风格文本展示“自定义方言层” |
| `Lowered IR` | 用 `func.func + arith.*` 展示更接近 MLIR 标准方言的结果 |
| `Interpreter` | 直接执行优化后的 AST，给出程序返回值和符号表 |

## 为什么先做 AST Pass

这个项目当前优先保证：

1. 结构完整
2. 演示稳定
3. 面试可讲清楚

因此优化先放在 AST 层，而不是强行依赖尚未稳定的 MLIR TableGen 环境。这样做的好处是：

- 可以清楚展示编译器分层
- 可以验证优化前后效果
- 可以在面试中解释“为什么要从语义稳定层开始优化”

## SSA 风格建模取舍

当前 IR 设计采用 SSA 风格的表达式结果：

- 常量表达式生成新的 `%vN`
- 二元运算基于已有 `%vN` 继续产生结果
- 变量赋值在 IR 中体现为“名字绑定到某个 SSA 值”

这样做的原因是：

- 更接近真正的 MLIR / LLVM 思维方式
- 便于解释 lowering
- 为后续接入真正的 dialect / op 定义留出空间

## 后续扩展路径

### 路线 A：继续工程化

- 为自定义 dialect 补全 `TableGen`
- 打开 `MLIR_DSL_ENABLE_TABLEGEN`
- 用真正的 `Dialect + Op` 类型替换当前文本 IR 发射

### 路线 B：继续语言能力

- 支持负号和一元表达式
- 支持浮点数
- 支持块级作用域
- 支持内建函数调用

### 路线 C：继续后端

- 迁移 AST Pass 到 MLIR Pass
- 增加真正的 LLVM Dialect lowering
- 接 JIT 或对象文件输出
