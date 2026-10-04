#include <gtest/gtest.h>

#include "parser.hpp"

TEST(Parser, ComplexExpression) {
    Parser parser("(5 div 04) * (06.230 - 7.9) / 45.05 mod foo((2 + 0.5) * pi, 89) ^ identifier");
    auto tree = parser.parse();
    std::string correct_string =
        "(((((number 5) div (number 04)) * ((number 06.230) - (number 7.9))) / (number 45.05))"
        " mod "
        "((func foo((((number 2) + (number 0.5)) * (id pi)), (number 89))) ^ (id identifier)))"
    ;
    ASSERT_EQ(tree->to_string(), correct_string);
}