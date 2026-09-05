#pragma once

#include "mlir/IR/OpDefinition.h"

namespace mlir {
namespace arithdsl {

#define GET_OP_CLASSES
#include "ArithDSLOps.h.inc"

} // namespace arithdsl
} // namespace mlir
