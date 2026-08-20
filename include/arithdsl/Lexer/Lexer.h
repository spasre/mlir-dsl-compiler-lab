#pragma once

#include "arithdsl/AST/AST.h"

#include <cstddef>
#include <string>
#include <string_view>

namespace arithdsl {

enum class TokenKind {
    EOFToken,
    Newline,
    Identifier,
    Integer,
    Equal,
    Plus,
    Minus,
    Star,
    Slash,
    LParen,
    RParen,
};

struct Token {
    TokenKind kind = TokenKind::EOFToken;
    std::string text;
    SourceLocation loc;

    Token() = default;
    Token(TokenKind kind, std::string text, SourceLocation loc)
        : kind(kind), text(std::move(text)), loc(loc) {}
};

class Lexer {
public:
    explicit Lexer(std::string_view source);

    Token nextToken();

private:
    char peekChar(std::size_t offset = 0) const;
    void advance(std::size_t count = 1);
    void skipSpacesAndTabs();
    Token lexIdentifierOrInteger();

private:
    std::string source_;
    std::size_t pos_ = 0;
    std::size_t line_ = 1;
    std::size_t column_ = 1;
};

} // namespace arithdsl
