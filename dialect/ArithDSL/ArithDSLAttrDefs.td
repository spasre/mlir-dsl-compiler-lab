include "mlir/IR/AttrTypeBase.td"

def ArithDSL_AttrDialect : Dialect {
  let name = "arithdsl";
  let cppNamespace = "::mlir::arithdsl";
}

// 当前版本常量直接复用内建 `I64Attr`，因此暂时不定义自定义 attribute。
// 后续如果要支持：
// 1. 源语言变量名元数据
// 2. 源码位置信息 attribute
// 3. 优化注释或 profiling hint
// 可以在这里继续扩展。
