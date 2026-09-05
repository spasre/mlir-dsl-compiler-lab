#include "arithdsl/Dialect/ArithDSLDialect.h"

#ifdef MLIR_DSL_ENABLE_TABLEGEN
#include "arithdsl/Dialect/ArithDSLOps.h"
#endif

using namespace mlir;
using namespace mlir::arithdsl;

ArithDSLDialect::ArithDSLDialect(MLIRContext *context)
    : Dialect(getDialectNamespace(), context, TypeID::get<ArithDSLDialect>()) {}

void ArithDSLDialect::initialize() {
#ifdef MLIR_DSL_ENABLE_TABLEGEN
  addOperations<
      ArithDSL_ConstantOp,
      ArithDSL_AddOp,
      ArithDSL_SubOp,
      ArithDSL_MulOp,
      ArithDSL_DivOp>();
#endif
}

void mlir::arithdsl::registerArithDSLDialect(DialectRegistry &registry) {
  registry.insert<ArithDSLDialect>();
}
