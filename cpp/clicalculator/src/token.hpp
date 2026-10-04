#pragma once
#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <string_view>

struct Range {
    size_t pos = 0;
    size_t len = 0;

    Range sup(this const Range& lhs, const Range& rhs) noexcept;
};

struct Token {
    enum Category {
        ERROR,
        END_OF_INPUT,
        LEFT_PARENTHESIS,
        RIGHT_PARENTHESIS,
        PLUS,
        MINUS,
        STAR,
        SLASH,
        CIRCUMFLEX,
        COMMA,
        KW_DIV,
        KW_MOD,
        NUMBER,
        ID,
        INVALID_ALNUM,
    };

    Category category;
    size_t position;
    std::string_view snippet;

    bool operator == (const Token&) const;
    
    Range get_range() const noexcept;
    std::string to_string() const;

    static const std::string_view category_name(Token::Category category) noexcept;
    static const std::string_view category_symbol(Token::Category category) noexcept;
};

#endif // include guard
