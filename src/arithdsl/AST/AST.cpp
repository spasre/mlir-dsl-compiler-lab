#include "arithdsl/AST/AST.h"

namespace arithdsl {

void Program::accept(ASTVisitor &visitor) {
    visitor.visit(*this);
}

void IntegerExpr::accept(ASTVisitor &visitor) {
    visitor.visit(*this);
}

void VariableExpr::accept(ASTVisitor &visitor) {
    visitor.visit(*this);
}

void BinaryExpr::accept(ASTVisitor &visitor) {
    visitor.visit(*this);
}

void AssignStmt::accept(ASTVisitor &visitor) {
    visitor.visit(*this);
}

} // namespace arithdsl