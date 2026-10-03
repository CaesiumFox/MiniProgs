#include <gtest/gtest.h>

#include <numbers>
#include <cmath>

#include "ast.hpp"

using std::literals::operator ""sv;

constexpr double EPSILON = 1e-6;

double real_fmod(double x, double y) {
    return std::fmod(std::fmod(x, y) + y, y);
}

double any_log(double base, double x) {
    return std::log(x) / std::log(base);
}

TEST(Ast, Number) {
    auto node_number = std::make_unique<NumberNode>("5.6"sv);
    ASSERT_NEAR(node_number->evaluate(), 5.6, EPSILON);
}

TEST(Ast, ID) {
    auto node_id = std::make_unique<IDNode>("pi"sv);
    ASSERT_NEAR(node_id->evaluate(), std::numbers::pi, EPSILON);
}

TEST(Ast, Binary) {
    auto node_number_1 = std::make_unique<NumberNode>("1"sv);
    auto node_number_2 = std::make_unique<NumberNode>("2"sv);
    auto node_add = std::make_unique<BinaryAdd>(std::move(node_number_1), std::move(node_number_2));
    ASSERT_NEAR(node_add->evaluate(), 3.0, EPSILON);
}

TEST(Ast, Unary) {
    auto node_number = std::make_unique<NumberNode>("1"sv);
    auto node_uminus = std::make_unique<UnaryMinus>(std::move(node_number));
    ASSERT_NEAR(node_uminus->evaluate(), -1.0, EPSILON);
}

TEST(Ast, Func) {
    auto node_id = std::make_unique<IDNode>("pi"sv);
    auto node_sin = std::make_unique<Function>("sin"sv, std::move(node_id));
    ASSERT_NEAR(node_sin->evaluate(), 0.0, EPSILON);
}

TEST(Ast, ComplexExpression) {
    // (5 div 04) * (06.230 - 7.987654321) / 45.05 mod log((2 + 0.5) * pi, 89) ^ phi

    auto node_number_1 = std::make_unique<NumberNode>("5"sv);
    auto node_number_2 = std::make_unique<NumberNode>("04"sv);
    auto node_int_div = std::make_unique<BinaryIntDiv>(std::move(node_number_1), std::move(node_number_2));
    auto node_number_3 = std::make_unique<NumberNode>("06.230"sv);
    auto node_number_4 = std::make_unique<NumberNode>("7.987654321"sv);
    auto node_sub = std::make_unique<BinarySub>(std::move(node_number_3), std::move(node_number_4));
    auto node_mul_1 = std::make_unique<BinaryMul>(std::move(node_int_div), std::move(node_sub));
    auto node_number_5 = std::make_unique<NumberNode>("45.05"sv);
    auto node_div = std::make_unique<BinaryRealDiv>(std::move(node_mul_1), std::move(node_number_5));
    auto node_number_6 = std::make_unique<NumberNode>("2"sv);
    auto node_number_7 = std::make_unique<NumberNode>("0.5"sv);
    auto node_add = std::make_unique<BinaryAdd>(std::move(node_number_6), std::move(node_number_7));
    auto node_id_1 = std::make_unique<IDNode>("pi"sv);
    auto node_mul_2 = std::make_unique<BinaryMul>(std::move(node_add), std::move(node_id_1));
    auto node_number_8 = std::make_unique<NumberNode>("89"sv);
    auto node_func = std::make_unique<Function>("log"sv, std::move(node_mul_2), std::move(node_number_8));
    auto node_id_2 = std::make_unique<IDNode>("phi"sv);
    auto node_pow = std::make_unique<BinaryPow>(std::move(node_func), std::move(node_id_2));
    auto node_mod = std::make_unique<BinaryMod>(std::move(node_div), std::move(node_pow));

    const double sample =
        real_fmod(
            (double(5 / 4) * (06.230 - 7.987654321) / 45.05),
            pow(any_log((2 + 0.5) * std::numbers::pi, 89), std::numbers::phi)
        )
    ;

    double actual = node_mod->evaluate(); 

    ASSERT_NEAR(actual, sample, EPSILON);
}
