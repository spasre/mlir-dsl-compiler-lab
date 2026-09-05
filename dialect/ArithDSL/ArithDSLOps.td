include "ArithDSLDialect.td"
include "mlir/IR/BuiltinTypes.td"
include "mlir/IR/OpBase.td"
include "mlir/Interfaces/InferTypeOpInterface.td"

class ArithDSL_Op<string mnemonic, list<Trait> traits = []> :
    Op<ArithDSL_Dialect, mnemonic, traits>;

class ArithDSL_BinaryOp<string mnemonic, string summaryText,
                        list<Trait> traits = []> :
    ArithDSL_Op<mnemonic, !listconcat([Pure, SameOperandsAndResultType], traits)> {
  let summary = summaryText;
  let description = [{
    这是 `arithdsl` 中的二元整数算术运算。两个输入与结果类型保持一致，
    当前版本默认使用 `i64`，便于和前端 AST 中的整数表达式一一对应。
  }];
  let arguments = (ins I64:$lhs, I64:$rhs);
  let results = (outs I64:$result);
  let assemblyFormat = "$lhs `,` $rhs attr-dict `:` type($result)";
}

def ArithDSL_ConstantOp : ArithDSL_Op<"constant", [Pure, ConstantLike]> {
  let summary = "integer constant";
  let description = [{
    `arithdsl.constant` 表示 DSL 层的整数字面量。
    这一层保留“源语言常量”的语义，后续 lowering 时再映射到标准 `arith.constant`。
  }];
  let arguments = (ins I64Attr:$value);
  let results = (outs I64:$result);
  let assemblyFormat = "$value attr-dict `:` type($result)";
}

def ArithDSL_AddOp : ArithDSL_BinaryOp<"add", "integer addition", [Commutative]>;

def ArithDSL_SubOp : ArithDSL_BinaryOp<"sub", "integer subtraction">;

def ArithDSL_MulOp : ArithDSL_BinaryOp<"mul", "integer multiplication", [Commutative]>;

def ArithDSL_DivOp : ArithDSL_BinaryOp<"div", "integer division"> {
  let description = [{
    `arithdsl.div` 表示带符号整数除法。语义上需要保证除数非零，
    真正的验证逻辑建议放在后续 C++ verifier 或 canonicalization pass 中。
  }];
}
