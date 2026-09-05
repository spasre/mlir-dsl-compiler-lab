#pragma once

#include "arithdsl/AST/AST.h"

#include <memory>

namespace arithdsl {

void runCanonicalization(Program &program);
void eliminateDeadAssignments(Program &program);
void optimizeProgram(Program &program);
void registerPasses();
}
