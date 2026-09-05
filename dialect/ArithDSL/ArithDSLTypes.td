include "mlir/IR/AttrTypeBase.td"

def ArithDSL_TypeDialect : Dialect {
  let name = "arithdsl";
  let cppNamespace = "::mlir::arithdsl";
}

// 当前版本 DSL 仅使用内建 `i64`，因此还没有引入自定义类型。
// 保留该文件是为了后续扩展：
// 1. `index` 风格的源码级整数类型
// 2. 向量/张量型数值类型
// 3. 带宽度信息的自定义整型包装
