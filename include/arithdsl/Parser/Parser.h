#pragma once

#include "arithdsl/AST/AST.h"
#include "arithdsl/Lexer/Lexer.h"

#include <memory>
#include <string>
#include <string_view>

namespace arithdsl {

class Parser {
public:
    explicit Parser(std::string_view source);
    explicit Parser(Lexer lexer);

    std::unique_ptr<Program> parseProgram();

private:
    void advance();
    const Token &currentToken() const { return currentToken_; }

    std::unique_ptr<Stmt> parseStatement();
    std::unique_ptr<AssignStmt> parseAssignStatement();

    std::unique_ptr<Expr> parseExpression();
    std::unique_ptr<Expr> parseAdditiveExpression();
    std::unique_ptr<Expr> parseMultiplicativeExpression();
    std::unique_ptr<Expr> parsePrimaryExpression();

    bool match(TokenKind kind);
    Token consume(TokenKind kind, std::string_view message);
    void skipNewlines();
    [[noreturn]] void reportError(std::string_view message, const Token &token) const;

private:
    Lexer lexer_;
    Token currentToken_;
};

} // namespace arithdsl
