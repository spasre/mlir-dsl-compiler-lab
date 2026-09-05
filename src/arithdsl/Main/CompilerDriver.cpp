#include "arithdsl/Main/CompilerDriver.h"

#include "arithdsl/Lowering/Lowering.h"
#include "arithdsl/Parser/Parser.h"
#include "arithdsl/Passes/Passes.h"

namespace arithdsl {

CompilationReport compileProgram(const std::string &source) {
  Parser rawParser(source);
  auto rawProgram = rawParser.parseProgram();

  Parser optimizedParser(source);
  auto optimizedProgram = optimizedParser.parseProgram();
  optimizeProgram(*optimizedProgram);

  CompilationReport report;
  report.rawProgram = std::move(rawProgram);
  report.optimizedProgram = std::move(optimizedProgram);
  report.rawHighLevelIR = emitHighLevelIR(*report.rawProgram);
  report.optimizedHighLevelIR = emitHighLevelIR(*report.optimizedProgram);
  report.rawLoweredIR = emitLoweredIR(*report.rawProgram);
  report.optimizedLoweredIR = emitLoweredIR(*report.optimizedProgram);
  return report;
}

} // namespace arithdsl
