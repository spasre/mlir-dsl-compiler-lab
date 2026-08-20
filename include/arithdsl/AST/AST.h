#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace arithdsl {

struct SourceLocation {
    std::size_t line = 1;
    std::size_t column = 1;

    SourceLocation() = default;
    SourceLocation(std::size_t line, std::size_t column) : line(line), column(column) {}
};

class ASTVisitor;

class ASTNode {
public:
    explicit ASTNode(SourceLocation loc = {}) : loc_(loc) {}
    virtual ~ASTNode() = default;

    const SourceLocation &location() const { return loc_; }

    virtual void accept(ASTVisitor &visitor) = 0;

private:
    SourceLocation loc_;
};

class Stmt : public ASTNode {
public:
    using ASTNode::ASTNode;
};

class Expr : public ASTNode {
public:
    using ASTNode::ASTNode;
};

class Program : public ASTNode {
public:
    using StatementList = std::vector<std::unique_ptr<Stmt>>;

    Program() = default;
    explicit Program(StatementList statements, SourceLocation loc = {})
        : ASTNode(loc), statements_(std::move(statements)) {}

    const StatementList &statements() const { return statements_; }
    StatementList &statements() { return statements_; }
    void addStatement(std::unique_ptr<Stmt> stmt) { statements_.push_back(std::move(stmt)); }

    void accept(ASTVisitor &visitor) override;

private:
    StatementList statements_;
};

class IntegerExpr : public Expr {
public:
    explicit IntegerExpr(long long value, SourceLocation loc = {})
        : Expr(loc), value_(value) {}

    long long value() const { return value_; }
    void accept(ASTVisitor &visitor) override;

private:
    long long value_;
};

class VariableExpr : public Expr {
public:
    explicit VariableExpr(std::string name, SourceLocation loc = {})
        : Expr(loc), name_(std::move(name)) {}

    const std::string &name() const { return name_; }
    void accept(ASTVisitor &visitor) override;

private:
    std::string name_;
};

class BinaryExpr : public Expr {
public:
    enum class Op {
        Add,
        Sub,
        Mul,
        Div,
    };

    BinaryExpr(Op op,
               std::unique_ptr<Expr> lhs,
               std::unique_ptr<Expr> rhs,
               SourceLocation loc = {})
        : Expr(loc), op_(op), lhs_(std::move(lhs)), rhs_(std::move(rhs)) {}

    Op op() const { return op_; }
    const Expr *lhs() const { return lhs_.get(); }
    const Expr *rhs() const { return rhs_.get(); }
    Expr *lhs() { return lhs_.get(); }
    Expr *rhs() { return rhs_.get(); }

    void accept(ASTVisitor &visitor) override;

private:
    Op op_;
    std::unique_ptr<Expr> lhs_;
    std::unique_ptr<Expr> rhs_;
};

class AssignStmt : public Stmt {
public:
    AssignStmt(std::string name, std::unique_ptr<Expr> value, SourceLocation loc = {})
        : Stmt(loc), name_(std::move(name)), value_(std::move(value)) {}

    const std::string &name() const { return name_; }
    const Expr *value() const { return value_.get(); }
    Expr *value() { return value_.get(); }

    void accept(ASTVisitor &visitor) override;

private:
    std::string name_;
    std::unique_ptr<Expr> value_;
};

class ASTVisitor {
public:
    virtual ~ASTVisitor() = default;

    virtual void visit(Program &node) = 0;
    virtual void visit(IntegerExpr &node) = 0;
    virtual void visit(VariableExpr &node) = 0;
    virtual void visit(BinaryExpr &node) = 0;
    virtual void visit(AssignStmt &node) = 0;
};

} // namespace arithdsl
