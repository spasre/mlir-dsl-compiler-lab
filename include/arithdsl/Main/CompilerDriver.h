#pragma once

#include "arithdsl/AST/AST.h"

#include <memory>
#include <string>

namespace arithdsl {

struct CompilationReport {
  std::unique_ptr<Program> rawProgram;
  std::unique_ptr<Program> optimizedProgram;
  std::string rawHighLevelIR;
  std::string optimizedHighLevelIR;
  std::string rawLoweredIR;
  std::string optimizedLoweredIR;
};

CompilationReport compileProgram(const std::string &source);

} // namespace arithdsl
