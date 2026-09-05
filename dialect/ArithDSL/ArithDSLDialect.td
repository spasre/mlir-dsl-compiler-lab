include "mlir/IR/DialectBase.td"
include "ArithDSLTypes.td"
include "ArithDSLAttrDefs.td"

def ArithDSL_Dialect : Dialect {
  let name = "arithdsl";
  let cppNamespace = "::mlir::arithdsl";
  let summary = "Arithmetic DSL dialect";
  let description = [{
    `arithdsl` 用来承载教学型四则表达式 DSL 的高层语义。
    当前阶段重点是把“源语言运算语义”建模清楚，再逐步推进到
    真实 MLIR operation 构造、标准方言 lowering 与执行后端。
  }];

  let useDefaultTypePrinterParser = 1;
  let useDefaultAttributePrinterParser = 1;
  let hasConstantMaterializer = 0;
}
