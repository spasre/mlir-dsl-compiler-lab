#pragma once

#include "mlir/IR/DialectRegistry.h"
#include "mlir/IR/Dialect.h"
#include "llvm/ADT/StringRef.h"

namespace mlir {
namespace arithdsl {

class ArithDSLDialect : public Dialect {
public:
  explicit ArithDSLDialect(MLIRContext *context);

  static StringRef getDialectNamespace() { return "arithdsl"; }

  void initialize() override;
};

void registerArithDSLDialect(DialectRegistry &registry);

} // namespace arithdsl
} // namespace mlir
