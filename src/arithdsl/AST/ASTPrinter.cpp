#include "arithdsl/AST/ASTPrinter.h"

#include <ostream>

namespace arithdsl {

ASTPrinter::ASTPrinter(std::ostream &os)
    : os_(os) {}

void ASTPrinter::indent() {
    for (std::size_t i = 0; i < indentLevel_; ++i) {
        os_ << "    ";
    }
}

void ASTPrinter::pushIndent() {
    ++indentLevel_;
}

void ASTPrinter::popIndent() {
    if (indentLevel_ > 0) {
        --indentLevel_;
    }
}

void ASTPrinter::printLocation(const SourceLocation &loc) {
    os_ << " @(" << loc.line << ", " << loc.column << ")";
}

const char *ASTPrinter::toString(BinaryExpr::Op op) {
    switch (op) {
    case BinaryExpr::Op::Add:
        return "+";
    case BinaryExpr::Op::Sub:
        return "-";
    case BinaryExpr::Op::Mul:
        return "*";
    case BinaryExpr::Op::Div:
        return "/";
    }
    return "?";
}

void ASTPrinter::print(Program &node) {
    node.accept(*this);
}

void ASTPrinter::visit(Program &node) {
    os_ << "Program";
    printLocation(node.location());
    os_ << '\n';

    pushIndent();
    for (const auto &stmt : node.statements()) {
        if (stmt) {
            stmt->accept(*this);
        }
    }
    popIndent();
}

void ASTPrinter::visit(IntegerExpr &node) {
    indent();
    os_ << "IntegerExpr(" << node.value() << ")";
    printLocation(node.location());
    os_ << '\n';
}

void ASTPrinter::visit(VariableExpr &node) {
    indent();
    os_ << "VariableExpr(" << node.name() << ")";
    printLocation(node.location());
    os_ << '\n';
}

void ASTPrinter::visit(BinaryExpr &node) {
    indent();
    os_ << "BinaryExpr(" << toString(node.op()) << ")";
    printLocation(node.location());
    os_ << '\n';

    pushIndent();
    if (node.lhs()) {
        node.lhs()->accept(*this);
    }
    if (node.rhs()) {
        node.rhs()->accept(*this);
    }
    popIndent();
}

void ASTPrinter::visit(AssignStmt &node) {
    indent();
    os_ << "AssignStmt(" << node.name() << ")";
    printLocation(node.location());
    os_ << '\n';

    pushIndent();
    if (node.value()) {
        node.value()->accept(*this);
    }
    popIndent();
}

void printAST(Program &node, std::ostream &os) {
    ASTPrinter printer(os);
    printer.print(node);
}

} // namespace arithdsl

