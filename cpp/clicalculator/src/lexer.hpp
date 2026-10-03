#pragma once
#ifndef LEXER_HPP
#define LEXER_HPP

#include <deque>
#include <string>

#include "token.hpp"

class Lexer {
public:
    Lexer(const std::string& input);
    Lexer(std::string&& input) noexcept;

    void reset() noexcept;
    void advance(size_t offset = 1) noexcept;
    Token get() noexcept;
    Token peek(size_t offset = 0) noexcept(false);

private:
    std::string input;
    size_t cursor;
    std::deque<Token> buffer;

    Token lex(size_t cursor) const noexcept;

    size_t skip_whitespaces(size_t cursor) const noexcept;

    size_t check_simple_token(size_t cursor, std::string_view model) const noexcept;
    size_t check_alnum(size_t cursor) const noexcept;
    Token::Category categorize_alnum(std::string_view) const noexcept;
    bool check_end(size_t cursor) const noexcept;
};

#endif // include guard
