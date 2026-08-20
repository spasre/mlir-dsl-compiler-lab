#pragma once

#include "arithdsl/AST/AST.h"

#include <iosfwd>

namespace arithdsl {

class ASTPrinter final : public ASTVisitor {
public:
    explicit ASTPrinter(std::ostream &os);

    void visit(Program &node) override;
    void visit(IntegerExpr &node) override;
    void visit(VariableExpr &node) override;
    void visit(BinaryExpr &node) override;
    void visit(AssignStmt &node) override;

    void print(Program &node);

private:
    void indent();
    void pushIndent();
    void popIndent();
    void printLocation(const SourceLocation &loc);
    static const char *toString(BinaryExpr::Op op);

private:
    std::ostream &os_;
    std::size_t indentLevel_ = 0;
};

void printAST(Program &node, std::ostream &os);

} // namespace arithdsl

