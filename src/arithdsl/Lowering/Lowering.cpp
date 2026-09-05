#include "arithdsl/Lowering/Lowering.h"

#include "arithdsl/Support/Diagnostics.h"

#include <map>
#include <sstream>
#include <string>
#include <unordered_map>

namespace arithdsl {
namespace {

long long evaluateExpr(const Expr &expr, const std::unordered_map<std::string, long long> &env) {
  if (const auto *integer = dynamic_cast<const IntegerExpr *>(&expr)) {
    return integer->value();
  }

  if (const auto *variable = dynamic_cast<const VariableExpr *>(&expr)) {
    auto it = env.find(variable->name());
    if (it == env.end()) {
      reportDiagnostic(variable->location(), "use of undefined variable '" + variable->name() + "'");
    }
    return it->second;
  }

  const auto *binary = dynamic_cast<const BinaryExpr *>(&expr);
  long long lhs = evaluateExpr(*binary->lhs(), env);
  long long rhs = evaluateExpr(*binary->rhs(), env);
  switch (binary->op()) {
  case BinaryExpr::Op::Add:
    return lhs + rhs;
  case BinaryExpr::Op::Sub:
    return lhs - rhs;
  case BinaryExpr::Op::Mul:
    return lhs * rhs;
  case BinaryExpr::Op::Div:
    if (rhs == 0) {
      reportDiagnostic(binary->location(), "division by zero");
    }
    return lhs / rhs;
  }
  reportDiagnostic(binary->location(), "unknown binary operator");
}

class StructuredIRBuilder {
public:
  explicit StructuredIRBuilder(IRDialectKind dialect)
      : dialect_(dialect) {
    module_.dialect = dialect;
    module_.function.name = "@main";
    module_.function.returnType = "i64";
    module_.dialectHeader = dialect == IRDialectKind::HighLevel ? "arithdsl.program" : "func.func @main() -> i64";
  }

  IRModule build(const Program &program) {
    for (const auto &stmt : program.statements()) {
      emitAssign(*dynamic_cast<const AssignStmt *>(stmt.get()));
    }

    if (dialect_ == IRDialectKind::Lowered && module_.function.instructions.empty()) {
      auto zero = nextValue();
      module_.function.instructions.push_back(
          IRInstruction{zero, "arith.constant", {"0"}, "i64", {}});
      lastValue_ = zero;
    }

    if (dialect_ == IRDialectKind::Lowered) {
      module_.function.returnValue = lastValue_;
    }

    return module_;
  }

private:
  std::string emitExpr(const Expr &expr) {
    if (const auto *integer = dynamic_cast<const IntegerExpr *>(&expr)) {
      std::string name = nextValue();
      module_.function.instructions.push_back(
          IRInstruction{name, constantOpName(), {std::to_string(integer->value())}, "i64", {}});
      return name;
    }

    if (const auto *variable = dynamic_cast<const VariableExpr *>(&expr)) {
      auto it = env_.find(variable->name());
      if (it == env_.end()) {
        reportDiagnostic(variable->location(), "use of undefined variable '" + variable->name() + "'");
      }
      return it->second;
    }

    const auto *binary = dynamic_cast<const BinaryExpr *>(&expr);
    std::string lhs = emitExpr(*binary->lhs());
    std::string rhs = emitExpr(*binary->rhs());
    std::string name = nextValue();
    module_.function.instructions.push_back(
        IRInstruction{name, binaryOpName(binary->op()), {lhs, rhs}, "i64", {}});
    return name;
  }

  void emitAssign(const AssignStmt &stmt) {
    std::string value = emitExpr(*stmt.value());
    env_[stmt.name()] = value;
    lastValue_ = value;
    if (dialect_ == IRDialectKind::HighLevel) {
      module_.function.instructions.push_back(
          IRInstruction{"", "", {}, "", "bind " + stmt.name() + " = " + value});
    } else {
      module_.function.instructions.push_back(
          IRInstruction{"", "", {}, "", "store " + stmt.name() + " -> " + value});
    }
  }

  const char *constantOpName() const {
    return dialect_ == IRDialectKind::HighLevel ? "arithdsl.constant" : "arith.constant";
  }

  const char *binaryOpName(BinaryExpr::Op op) const {
    if (dialect_ == IRDialectKind::HighLevel) {
      switch (op) {
      case BinaryExpr::Op::Add:
        return "arithdsl.add";
      case BinaryExpr::Op::Sub:
        return "arithdsl.sub";
      case BinaryExpr::Op::Mul:
        return "arithdsl.mul";
      case BinaryExpr::Op::Div:
        return "arithdsl.div";
      }
    }

    switch (op) {
    case BinaryExpr::Op::Add:
      return "arith.addi";
    case BinaryExpr::Op::Sub:
      return "arith.subi";
    case BinaryExpr::Op::Mul:
      return "arith.muli";
    case BinaryExpr::Op::Div:
      return "arith.divsi";
    }
    return "arith.unknown";
  }

  std::string nextValue() { return "%v" + std::to_string(counter_++); }

  IRDialectKind dialect_;
  IRModule module_;
  std::unordered_map<std::string, std::string> env_;
  std::string lastValue_;
  int counter_ = 0;
};

std::string renderModule(const IRModule &module) {
  std::ostringstream os;
  os << "module {\n";
  if (module.dialect == IRDialectKind::HighLevel) {
    os << "  " << module.dialectHeader << " {\n";
    for (const auto &inst : module.function.instructions) {
      if (!inst.comment.empty()) {
        os << "    // " << inst.comment << "\n";
        continue;
      }
      os << "    " << inst.result << " = " << inst.opName << ' ';
      if (inst.operands.size() == 1) {
        os << inst.operands[0];
      } else if (inst.operands.size() == 2) {
        os << inst.operands[0] << ", " << inst.operands[1];
      }
      os << " : " << inst.typeName << "\n";
    }
    os << "  }\n";
    os << "}\n";
    return os.str();
  }

  os << "  " << module.dialectHeader << " {\n";
  for (const auto &inst : module.function.instructions) {
    if (!inst.comment.empty()) {
      os << "    // " << inst.comment << "\n";
      continue;
    }
    os << "    " << inst.result << " = " << inst.opName << ' ';
    if (inst.operands.size() == 1) {
      os << inst.operands[0];
    } else if (inst.operands.size() == 2) {
      os << inst.operands[0] << ", " << inst.operands[1];
    }
    os << " : " << inst.typeName << "\n";
  }
  if (!module.function.returnValue.empty()) {
    os << "    return " << module.function.returnValue << " : " << module.function.returnType << "\n";
  }
  os << "  }\n";
  os << "}\n";
  return os.str();
}

} // namespace

std::string emitHighLevelIR(const Program &program) {
  return renderModule(StructuredIRBuilder(IRDialectKind::HighLevel).build(program));
}

std::string emitLoweredIR(const Program &program) {
  return renderModule(StructuredIRBuilder(IRDialectKind::Lowered).build(program));
}

ExecutionResult executeProgram(const Program &program) {
  std::unordered_map<std::string, long long> env;
  ExecutionResult result;

  for (const auto &stmt : program.statements()) {
    const auto *assign = dynamic_cast<const AssignStmt *>(stmt.get());
    long long value = evaluateExpr(*assign->value(), env);
    env[assign->name()] = value;
    result.returnValue = value;
  }

  std::map<std::string, long long> ordered(env.begin(), env.end());
  for (const auto &[name, value] : ordered) {
    result.symbols.emplace_back(name, value);
  }

  return result;
}

void registerLoweringPasses() {}

} // namespace arithdsl
