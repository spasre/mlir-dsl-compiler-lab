#include "arithdsl/Passes/Passes.h"

#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

namespace arithdsl {
namespace {

void collectVariables(const Expr &expr, std::unordered_set<std::string> &vars) {
  if (const auto *variable = dynamic_cast<const VariableExpr *>(&expr)) {
    vars.insert(variable->name());
    return;
  }

  const auto *binary = dynamic_cast<const BinaryExpr *>(&expr);
  if (!binary) {
    return;
  }

  collectVariables(*binary->lhs(), vars);
  collectVariables(*binary->rhs(), vars);
}

} // namespace

void eliminateDeadAssignments(Program &program) {
  auto &statements = program.statements();
  if (statements.empty()) {
    return;
  }

  std::vector<std::unique_ptr<Stmt>> kept;
  kept.reserve(statements.size());
  std::unordered_set<std::string> live;

  auto *lastAssign = dynamic_cast<AssignStmt *>(statements.back().get());
  if (lastAssign) {
    live.insert(lastAssign->name());
  }

  for (std::size_t index = statements.size(); index > 0; --index) {
    auto &stmtPtr = statements[index - 1];
    auto *assign = dynamic_cast<AssignStmt *>(stmtPtr.get());
    if (!assign) {
      kept.push_back(std::move(stmtPtr));
      continue;
    }

    const bool isLastStatement = (index == statements.size());
    const bool isLive = live.find(assign->name()) != live.end();
    if (!isLastStatement && !isLive) {
      continue;
    }

    live.erase(assign->name());
    collectVariables(*assign->value(), live);
    kept.push_back(std::move(stmtPtr));
  }

  std::reverse(kept.begin(), kept.end());
  statements = std::move(kept);
}

} // namespace arithdsl
