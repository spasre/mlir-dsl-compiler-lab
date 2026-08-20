#include "arithdsl/Lexer/Lexer.h"

#include <cctype>
#include <stdexcept>
#include <utility>

namespace arithdsl {

Lexer::Lexer(std::string_view source)
    : source_(source) {}

char Lexer::peekChar(std::size_t offset) const {
    std::size_t index = pos_ + offset;
    if (index >= source_.size()) {
        return '\0';
    }
    return source_[index];
}

void Lexer::advance(std::size_t count) {
    for (std::size_t i = 0; i < count; ++i) {
        if (pos_ >= source_.size()) {
            return;
        }

        char ch = source_[pos_++];
        if (ch == '\n') {
            ++line_;
            column_ = 1;
        } else {
            ++column_;
        }
    }
}

void Lexer::skipSpacesAndTabs() {
    while (true) {
        char ch = peekChar();
        if (ch == ' ' || ch == '\t' || ch == '\r') {
            advance();
            continue;
        }
        break;
    }
}

Token Lexer::lexIdentifierOrInteger() {
    SourceLocation startLoc{line_, column_};
    std::string text;

    char ch = peekChar();
    if (std::isalpha(static_cast<unsigned char>(ch)) || ch == '_') {
        while (true) {
            ch = peekChar();
            if (std::isalnum(static_cast<unsigned char>(ch)) || ch == '_') {
                text.push_back(ch);
                advance();
                continue;
            }
            break;
        }
        return Token(TokenKind::Identifier, std::move(text), startLoc);
    }

    while (true) {
        ch = peekChar();
        if (std::isdigit(static_cast<unsigned char>(ch))) {
            text.push_back(ch);
            advance();
            continue;
        }
        break;
    }
    return Token(TokenKind::Integer, std::move(text), startLoc);
}

Token Lexer::nextToken() {
    skipSpacesAndTabs();

    SourceLocation startLoc{line_, column_};
    char ch = peekChar();

    if (ch == '\0') {
        return Token(TokenKind::EOFToken, "", startLoc);
    }

    if (ch == '\n') {
        advance();
        return Token(TokenKind::Newline, "\n", startLoc);
    }

    if (ch == '=') {
        advance();
        return Token(TokenKind::Equal, "=", startLoc);
    }

    if (ch == '+') {
        advance();
        return Token(TokenKind::Plus, "+", startLoc);
    }

    if (ch == '-') {
        advance();
        return Token(TokenKind::Minus, "-", startLoc);
    }

    if (ch == '*') {
        advance();
        return Token(TokenKind::Star, "*", startLoc);
    }

    if (ch == '/') {
        advance();
        return Token(TokenKind::Slash, "/", startLoc);
    }

    if (ch == '(') {
        advance();
        return Token(TokenKind::LParen, "(", startLoc);
    }

    if (ch == ')') {
        advance();
        return Token(TokenKind::RParen, ")", startLoc);
    }

    if (std::isalpha(static_cast<unsigned char>(ch)) || ch == '_' ||
        std::isdigit(static_cast<unsigned char>(ch))) {
        return lexIdentifierOrInteger();
    }

    throw std::runtime_error(
        "Unexpected character at line " + std::to_string(startLoc.line) +
        ", column " + std::to_string(startLoc.column) + ": " + std::string(1, ch));
}

} // namespace arithdsl
