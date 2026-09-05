#pragma once

#include "arithdsl/AST/AST.h"

#include <string>
#include <utility>
#include <vector>

namespace arithdsl {

enum class IRDialectKind {
  HighLevel,
  Lowered,
};

struct IRInstruction {
  std::string result;
  std::string opName;
  std::vector<std::string> operands;
  std::string typeName = "i64";
  std::string comment;
};

struct IRFunction {
  std::string name = "@main";
  std::string returnType = "i64";
  std::string returnValue;
  std::vector<IRInstruction> instructions;
};

struct IRModule {
  IRDialectKind dialect = IRDialectKind::HighLevel;
  std::string dialectHeader;
  IRFunction function;
};

struct ExecutionResult {
  long long returnValue = 0;
  std::vector<std::pair<std::string, long long>> symbols;
};

std::string emitHighLevelIR(const Program &program);
std::string emitLoweredIR(const Program &program);
ExecutionResult executeProgram(const Program &program);
void registerLoweringPasses();
}
