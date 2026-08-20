#include "arithdsl/Parser/Parser.h"

#include <stdexcept>
#include <string>
#include <utility>

namespace arithdsl {

Parser::Parser(std::string_view source)
    : lexer_(source) {
    advance();
}

Parser::Parser(Lexer lexer)
    : lexer_(std::move(lexer)) {
    advance();
}

void Parser::advance() {
    currentToken_ = lexer_.nextToken();
}

std::unique_ptr<Program> Parser::parseProgram() {
    auto program = std::make_unique<Program>();
    skipNewlines();

    while (currentToken().kind != TokenKind::EOFToken) {
        program->addStatement(parseStatement());
        skipNewlines();
    }

    return program;
}

std::unique_ptr<Stmt> Parser::parseStatement() {
    return parseAssignStatement();
}

std::unique_ptr<AssignStmt> Parser::parseAssignStatement() {
    Token ident = consume(TokenKind::Identifier, "expected identifier at start of assignment");
    consume(TokenKind::Equal, "expected '=' after identifier");
    auto expr = parseExpression();
    return std::make_unique<AssignStmt>(ident.text, std::move(expr), ident.loc);
}

std::unique_ptr<Expr> Parser::parseExpression() {
    return parseAdditiveExpression();
}

std::unique_ptr<Expr> Parser::parseAdditiveExpression() {
    auto lhs = parseMultiplicativeExpression();

    while (true) {
        TokenKind kind = currentToken().kind;
        if (kind != TokenKind::Plus && kind != TokenKind::Minus) {
            break;
        }

        Token opToken = currentToken();
        advance();
        auto rhs = parseMultiplicativeExpression();

        BinaryExpr::Op op = (kind == TokenKind::Plus)
            ? BinaryExpr::Op::Add
            : BinaryExpr::Op::Sub;

        lhs = std::make_unique<BinaryExpr>(op, std::move(lhs), std::move(rhs), opToken.loc);
    }

    return lhs;
}

std::unique_ptr<Expr> Parser::parseMultiplicativeExpression() {
    auto lhs = parsePrimaryExpression();

    while (true) {
        TokenKind kind = currentToken().kind;
        if (kind != TokenKind::Star && kind != TokenKind::Slash) {
            break;
        }

        Token opToken = currentToken();
        advance();
        auto rhs = parsePrimaryExpression();

        BinaryExpr::Op op = (kind == TokenKind::Star)
            ? BinaryExpr::Op::Mul
            : BinaryExpr::Op::Div;

        lhs = std::make_unique<BinaryExpr>(op, std::move(lhs), std::move(rhs), opToken.loc);
    }

    return lhs;
}

std::unique_ptr<Expr> Parser::parsePrimaryExpression() {
    const Token &token = currentToken();

    if (token.kind == TokenKind::Integer) {
        Token intToken = token;
        advance();
        return std::make_unique<IntegerExpr>(std::stoll(intToken.text), intToken.loc);
    }

    if (token.kind == TokenKind::Identifier) {
        Token identToken = token;
        advance();
        return std::make_unique<VariableExpr>(identToken.text, identToken.loc);
    }

    if (token.kind == TokenKind::LParen) {
        advance();
        auto expr = parseExpression();
        consume(TokenKind::RParen, "expected ')' after expression");
        return expr;
    }

    reportError("expected integer literal, identifier, or parenthesized expression", token);
}

bool Parser::match(TokenKind kind) {
    if (currentToken().kind != kind) {
        return false;
    }

    advance();
    return true;
}

Token Parser::consume(TokenKind kind, std::string_view message) {
    const Token &token = currentToken();
    if (token.kind != kind) {
        reportError(message, token);
    }

    Token consumed = token;
    advance();
    return consumed;
}

void Parser::skipNewlines() {
    while (match(TokenKind::Newline)) {
    }
}

[[noreturn]] void Parser::reportError(std::string_view message, const Token &token) const {
    throw std::runtime_error(
        std::string(message) +
        " at line " + std::to_string(token.loc.line) +
        ", column " + std::to_string(token.loc.column));
}

} // namespace arithdsl
