#include <gtest/gtest.h>

#include "parser.hpp"

TEST(Parser, ComplexExpression) {
    Parser parser("(5 div 04) * (06.230 - 7.9) / 45.05 mod foo((2 + 0.5) * pi, 89) ^ identifier");
    auto tree = parser.parse();
    std::string correct_string =
        "(((((number 5.000000) div (number 4.000000)) * ((number 6.230000) - (number 7.900000))) / (number 45.050000))"
        " mod "
        "((func foo((((number 2.000000) + (number 0.500000)) * (id pi)), (number 89.000000))) ^ (id identifier)))"
    ;
    ASSERT_EQ(tree->to_string(), correct_string);
}