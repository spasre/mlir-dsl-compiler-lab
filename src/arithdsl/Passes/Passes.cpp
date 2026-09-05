#include "arithdsl/Passes/Passes.h"

namespace arithdsl {

void optimizeProgram(Program &program) {
  runCanonicalization(program);
  eliminateDeadAssignments(program);
}

void registerPasses() {}

} // namespace arithdsl
