#include <gtest/gtest.h>

#include "lexer.hpp"

using std::literals::operator ""sv;

inline void PrintTo(const Token& x, std::ostream* os) {
    *os << x.to_string();
}

TEST(Lexer, ComplexExpression) {
    Lexer lexer("(5 div 04) * (06.230 - 7.987654321) / 45.05 mod foo((2 + 0.5) * pi, 89) ^ identifier");
    
    using enum Token::Category;

    ASSERT_EQ(lexer.get(), (Token{ LEFT_PARENTHESIS, 0, "(" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 1, "5" }));
    ASSERT_EQ(lexer.get(), (Token{ KW_DIV, 3, "div" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 7, "04" }));
    ASSERT_EQ(lexer.get(), (Token{ RIGHT_PARENTHESIS, 9, ")" }));
    ASSERT_EQ(lexer.get(), (Token{ STAR, 11, "*" }));
    ASSERT_EQ(lexer.get(), (Token{ LEFT_PARENTHESIS, 13, "(" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 14, "06.230" }));
    ASSERT_EQ(lexer.get(), (Token{ MINUS, 21, "-" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 23, "7.987654321" }));
    ASSERT_EQ(lexer.get(), (Token{ RIGHT_PARENTHESIS, 34, ")" }));
    ASSERT_EQ(lexer.get(), (Token{ SLASH, 36, "/" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 38, "45.05" }));
    ASSERT_EQ(lexer.get(), (Token{ KW_MOD, 44, "mod" }));
    ASSERT_EQ(lexer.get(), (Token{ ID, 48, "foo" }));
    ASSERT_EQ(lexer.get(), (Token{ LEFT_PARENTHESIS, 51, "(" }));
    ASSERT_EQ(lexer.get(), (Token{ LEFT_PARENTHESIS, 52, "(" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 53, "2" }));
    ASSERT_EQ(lexer.get(), (Token{ PLUS, 55, "+" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 57, "0.5" }));
    ASSERT_EQ(lexer.get(), (Token{ RIGHT_PARENTHESIS, 60, ")" }));
    ASSERT_EQ(lexer.get(), (Token{ STAR, 62, "*" }));
    ASSERT_EQ(lexer.get(), (Token{ ID, 64, "pi" }));
    ASSERT_EQ(lexer.get(), (Token{ COMMA, 66, "," }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 68, "89" }));
    ASSERT_EQ(lexer.get(), (Token{ RIGHT_PARENTHESIS, 70, ")" }));
    ASSERT_EQ(lexer.get(), (Token{ CIRCUMFLEX, 72, "^" }));
    ASSERT_EQ(lexer.get(), (Token{ ID, 74, "identifier" }));
    ASSERT_EQ(lexer.get(), (Token{ END_OF_INPUT, 84, {} }));
}

TEST(Lexer, NarrowExpression) {
    Lexer lexer("(5 div 04)*(06.230-7.987654321)/45.05 mod foo((2+0.5)*pi,89)^identifier");
    
    using enum Token::Category;

    ASSERT_EQ(lexer.get(), (Token{ LEFT_PARENTHESIS, 0, "(" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 1, "5" }));
    ASSERT_EQ(lexer.get(), (Token{ KW_DIV, 3, "div" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 7, "04" }));
    ASSERT_EQ(lexer.get(), (Token{ RIGHT_PARENTHESIS, 9, ")" }));
    ASSERT_EQ(lexer.get(), (Token{ STAR, 10, "*" }));
    ASSERT_EQ(lexer.get(), (Token{ LEFT_PARENTHESIS, 11, "(" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 12, "06.230" }));
    ASSERT_EQ(lexer.get(), (Token{ MINUS, 18, "-" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 19, "7.987654321" }));
    ASSERT_EQ(lexer.get(), (Token{ RIGHT_PARENTHESIS, 30, ")" }));
    ASSERT_EQ(lexer.get(), (Token{ SLASH, 31, "/" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 32, "45.05" }));
    ASSERT_EQ(lexer.get(), (Token{ KW_MOD, 38, "mod" }));
    ASSERT_EQ(lexer.get(), (Token{ ID, 42, "foo" }));
    ASSERT_EQ(lexer.get(), (Token{ LEFT_PARENTHESIS, 45, "(" }));
    ASSERT_EQ(lexer.get(), (Token{ LEFT_PARENTHESIS, 46, "(" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 47, "2" }));
    ASSERT_EQ(lexer.get(), (Token{ PLUS, 48, "+" }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 49, "0.5" }));
    ASSERT_EQ(lexer.get(), (Token{ RIGHT_PARENTHESIS, 52, ")" }));
    ASSERT_EQ(lexer.get(), (Token{ STAR, 53, "*" }));
    ASSERT_EQ(lexer.get(), (Token{ ID, 54, "pi" }));
    ASSERT_EQ(lexer.get(), (Token{ COMMA, 56, "," }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 57, "89" }));
    ASSERT_EQ(lexer.get(), (Token{ RIGHT_PARENTHESIS, 59, ")" }));
    ASSERT_EQ(lexer.get(), (Token{ CIRCUMFLEX, 60, "^" }));
    ASSERT_EQ(lexer.get(), (Token{ ID, 61, "identifier" }));
    ASSERT_EQ(lexer.get(), (Token{ END_OF_INPUT, 71, {} }));
}

TEST(Lexer, InvalidAlnums) {
    Lexer lexer("1.1 1..1 1.1.1 11.11.11 0x57 54div7 5mod1 div5 mod13.6");
    
    using enum Token::Category;

    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 0, "1.1" }));
    ASSERT_EQ(lexer.get(), (Token{ INVALID_ALNUM, 4, "1..1" }));
    ASSERT_EQ(lexer.get(), (Token{ INVALID_ALNUM, 9, "1.1.1" }));
    ASSERT_EQ(lexer.get(), (Token{ INVALID_ALNUM, 15, "11.11.11" }));
    ASSERT_EQ(lexer.get(), (Token{ INVALID_ALNUM, 24, "0x57" }));
    ASSERT_EQ(lexer.get(), (Token{ INVALID_ALNUM, 29, "54div7" }));
    ASSERT_EQ(lexer.get(), (Token{ INVALID_ALNUM, 36, "5mod1" }));
    ASSERT_EQ(lexer.get(), (Token{ ID, 42, "div5" }));
    ASSERT_EQ(lexer.get(), (Token{ ID, 47, "mod13" }));
    ASSERT_EQ(lexer.get(), (Token{ ERROR, 52, "." }));
    ASSERT_EQ(lexer.get(), (Token{ NUMBER, 53, "6" }));
    ASSERT_EQ(lexer.get(), (Token{ END_OF_INPUT, 54, {} }));
}

TEST(Lexer, PeekOut) {
    Lexer lexer("1+2");

    using enum Token::Category;

    ASSERT_EQ(lexer.peek(0), (Token{ NUMBER, 0, "1" }));
    ASSERT_EQ(lexer.peek(1), (Token{ PLUS, 1, "+" }));
    ASSERT_EQ(lexer.peek(2), (Token{ NUMBER, 2, "2" }));
    ASSERT_EQ(lexer.peek(3), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(4), (Token{ END_OF_INPUT, 3, {} }));

    lexer.advance(1);

    ASSERT_EQ(lexer.peek(0), (Token{ PLUS, 1, "+" }));
    ASSERT_EQ(lexer.peek(1), (Token{ NUMBER, 2, "2" }));
    ASSERT_EQ(lexer.peek(2), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(3), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(4), (Token{ END_OF_INPUT, 3, {} }));

    lexer.advance(1);

    ASSERT_EQ(lexer.peek(0), (Token{ NUMBER, 2, "2" }));
    ASSERT_EQ(lexer.peek(1), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(2), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(3), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(4), (Token{ END_OF_INPUT, 3, {} }));

    lexer.advance(1);

    ASSERT_EQ(lexer.peek(0), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(1), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(2), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(3), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(4), (Token{ END_OF_INPUT, 3, {} }));

    lexer.advance(1);

    ASSERT_EQ(lexer.peek(0), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(1), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(2), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(3), (Token{ END_OF_INPUT, 3, {} }));
    ASSERT_EQ(lexer.peek(4), (Token{ END_OF_INPUT, 3, {} }));
}
