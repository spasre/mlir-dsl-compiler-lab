#include "arithdsl/Passes/Passes.h"

#include "arithdsl/Support/Diagnostics.h"

#include <string>
#include <unordered_map>

namespace arithdsl {
namespace {

using ConstantEnv = std::unordered_map<std::string, long long>;

std::unique_ptr<Expr> cloneExpr(const Expr &expr) {
  if (const auto *integer = dynamic_cast<const IntegerExpr *>(&expr)) {
    return std::make_unique<IntegerExpr>(integer->value(), integer->location());
  }

  if (const auto *variable = dynamic_cast<const VariableExpr *>(&expr)) {
    return std::make_unique<VariableExpr>(variable->name(), variable->location());
  }

  const auto *binary = dynamic_cast<const BinaryExpr *>(&expr);
  return std::make_unique<BinaryExpr>(binary->op(), cloneExpr(*binary->lhs()), cloneExpr(*binary->rhs()),
                                      binary->location());
}

std::unique_ptr<Expr> makeInteger(long long value, const SourceLocation &loc) {
  return std::make_unique<IntegerExpr>(value, loc);
}

bool isIntegerValue(const Expr &expr, long long value) {
  const auto *integer = dynamic_cast<const IntegerExpr *>(&expr);
  return integer && integer->value() == value;
}

long long evalBinary(BinaryExpr::Op op, long long lhs, long long rhs, const SourceLocation &loc) {
  switch (op) {
  case BinaryExpr::Op::Add:
    return lhs + rhs;
  case BinaryExpr::Op::Sub:
    return lhs - rhs;
  case BinaryExpr::Op::Mul:
    return lhs * rhs;
  case BinaryExpr::Op::Div:
    if (rhs == 0) {
      reportDiagnostic(loc, "division by zero during constant folding");
    }
    return lhs / rhs;
  }
  reportDiagnostic(loc, "unknown binary operator");
}

std::unique_ptr<Expr> simplifyBinary(BinaryExpr::Op op,
                                     std::unique_ptr<Expr> lhs,
                                     std::unique_ptr<Expr> rhs,
                                     const SourceLocation &loc) {
  const auto *lhsInteger = dynamic_cast<const IntegerExpr *>(lhs.get());
  const auto *rhsInteger = dynamic_cast<const IntegerExpr *>(rhs.get());
  if (lhsInteger && rhsInteger) {
    return makeInteger(evalBinary(op, lhsInteger->value(), rhsInteger->value(), loc), loc);
  }

  switch (op) {
  case BinaryExpr::Op::Add:
    if (isIntegerValue(*lhs, 0)) {
      return rhs;
    }
    if (isIntegerValue(*rhs, 0)) {
      return lhs;
    }
    break;
  case BinaryExpr::Op::Sub:
    if (isIntegerValue(*rhs, 0)) {
      return lhs;
    }
    break;
  case BinaryExpr::Op::Mul:
    if (isIntegerValue(*lhs, 0) || isIntegerValue(*rhs, 0)) {
      return makeInteger(0, loc);
    }
    if (isIntegerValue(*lhs, 1)) {
      return rhs;
    }
    if (isIntegerValue(*rhs, 1)) {
      return lhs;
    }
    break;
  case BinaryExpr::Op::Div:
    if (isIntegerValue(*rhs, 1)) {
      return lhs;
    }
    break;
  }

  return std::make_unique<BinaryExpr>(op, std::move(lhs), std::move(rhs), loc);
}

std::unique_ptr<Expr> propagateExpr(const Expr &expr, const ConstantEnv &env) {
  if (const auto *integer = dynamic_cast<const IntegerExpr *>(&expr)) {
    return cloneExpr(*integer);
  }

  if (const auto *variable = dynamic_cast<const VariableExpr *>(&expr)) {
    auto it = env.find(variable->name());
    if (it != env.end()) {
      return makeInteger(it->second, variable->location());
    }
    return cloneExpr(*variable);
  }

  const auto *binary = dynamic_cast<const BinaryExpr *>(&expr);
  auto lhs = propagateExpr(*binary->lhs(), env);
  auto rhs = propagateExpr(*binary->rhs(), env);
  return simplifyBinary(binary->op(), std::move(lhs), std::move(rhs), binary->location());
}

} // namespace

void runCanonicalization(Program &program) {
  ConstantEnv env;

  for (auto &stmtPtr : program.statements()) {
    auto *assign = dynamic_cast<AssignStmt *>(stmtPtr.get());
    auto optimizedValue = propagateExpr(*assign->value(), env);

    if (const auto *integer = dynamic_cast<const IntegerExpr *>(optimizedValue.get())) {
      env[assign->name()] = integer->value();
    } else {
      env.erase(assign->name());
    }

    stmtPtr = std::make_unique<AssignStmt>(assign->name(), std::move(optimizedValue), assign->location());
  }
}

} // namespace arithdsl
