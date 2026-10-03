#include "ast.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <numbers>
#include <ranges>
#include <string_view>

#include "exceptions.hpp"

using std::literals::operator ""sv;

namespace {
    static inline constexpr double real_fmod(double x, double y) noexcept {
        double m = std::fmod(x, y);
        if (m < 0) m += std::abs(y);
        return m;
    }

    const std::function<double(const std::vector<double>&)> NULL_FUNCTON = [](const std::vector<double>&) -> double {
        return 0.0;
    };

    template<typename T>
    constexpr bool array_dict_comparator(
        const std::pair<std::string_view, T>& left,
        const std::pair<std::string_view, T>& right
    ) {
        return left.first < left.right;
    }

    template<typename T>
    constexpr std::string_view array_dict_projection(
        const std::pair<std::string_view, T>& x
    ) {
        return x.first;
    }

    template<typename T, size_t N>
    constexpr std::array<std::pair<std::string_view, std::remove_cv_t<T>>, N> make_array_dict(
        std::pair<std::string_view, T> (&&a)[N]
    ) {
        auto arr = std::to_array(std::forward<std::pair<std::string_view, T>[N]>(a));
        std::ranges::sort(
            arr,
            {},
            array_dict_projection<T>
        );
        return arr;
    }

    const auto CONSTANTS = make_array_dict<double>({
        { "e"sv, std::numbers::e },
        { "phi"sv, std::numbers::phi },
        { "pi"sv, std::numbers::pi },
    });

    using MathFunction = std::function<double(const std::vector<double>&)>;

    void assure_arg_count(std::string_view name, size_t count, const std::vector<double>& args) {
        if (args.size() != count) {
            throw WrongFunctionArgumentCountException(name, count);
        }
    }

    const auto FUNCTIONS = make_array_dict<MathFunction>({
        {
            "sin"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("sin"sv, 1, args);
                return std::sin(args[0]);
            }
        },
        {
            "cos"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("cos"sv, 1, args);
                return std::cos(args[0]);
            }
        },
        {
            "tan"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("tan"sv, 1, args);
                return std::tan(args[0]);
            }
        },
        {
            "asin"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("asin"sv, 1, args);
                return std::asin(args[0]);
            }
        },
        {
            "acos"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("acos"sv, 1, args);
                return std::acos(args[0]);
            }
        },
        {
            "atan"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("atan"sv, 1, args);
                return std::atan(args[0]);
            }
        },
        {
            "sinh"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("sinh"sv, 1, args);
                return std::sinh(args[0]);
            }
        },
        {
            "cosh"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("cosh"sv, 1, args);
                return std::cosh(args[0]);
            }
        },
        {
            "tanh"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("tanh"sv, 1, args);
                return std::tanh(args[0]);
            }
        },
        {
            "asinh"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("asinh"sv, 1, args);
                return std::asinh(args[0]);
            }
        },
        {
            "acosh"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("acosh"sv, 1, args);
                return std::acosh(args[0]);
            }
        },
        {
            "atanh"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("atanh"sv, 1, args);
                return std::atanh(args[0]);
            }
        },
        {
            "sqrt"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("sqrt"sv, 1, args);
                return std::sqrt(args[0]);
            }
        },
        {
            "cbrt"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("cbrt"sv, 1, args);
                return std::cbrt(args[0]);
            }
        },
        {
            "log"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("log"sv, 2, args);
                return std::log(args[1]) / std::log(args[0]);
            }
        },
        {
            "ln"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("log"sv, 2, args);
                return std::log(args[1]) / std::log(std::numbers::e);
            }
        },
        {
            "lg"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("log"sv, 2, args);
                return std::log(args[1]) / std::log(10.0);
            }
        },
        {
            "lb"sv,
            [](const std::vector<double>& args) {
                assure_arg_count("log"sv, 2, args);
                return std::log(args[1]) / std::log(2.0);
            }
        },
    });
} // anonymous namespace



// Node

Node::~Node() = default;

std::string Node::to_string() const {
    return "(node)";
}



// IDNode

IDNode::IDNode(std::string_view snippet)
try:
    id(snippet)
{}
catch (std::length_error& e) {
    throw; // TODO: exception
}

double IDNode::evaluate() const {
    if (
        auto it = std::ranges::lower_bound(
            CONSTANTS,
            std::string_view(id),
            {},
            array_dict_projection<double>
        );
        it != CONSTANTS.end() && it->first == id
    ) {
        return it->second;
    }
    throw UnknownIDException(id);
}

std::string IDNode::to_string() const {
    return "(id " + id + ")";
}



// NumberNode

NumberNode::NumberNode(std::string_view snippet)
try:
    value(std::stod(std::string(snippet)))
{}
catch (std::invalid_argument& e) {
    throw; // TODO: exception
}
catch (std::out_of_range& e) {
    throw; // TODO: exception
}
catch (std::length_error& e) {
    throw; // TODO: exception
}

double NumberNode::evaluate() const {
    return value;
}

std::string NumberNode::to_string() const {
    return "(number " + std::to_string(value) + ")";
}



// UnaryOperation

UnaryOperation::UnaryOperation(
    std::unique_ptr<Node>&& subexpr
):
    subexpr(std::move(subexpr))
{}

double UnaryOperation::evaluate() const {
    return operation(subexpr->evaluate());
}

std::string UnaryOperation::to_string() const {
    return "(" + operation_symbol() + " " + subexpr->to_string() + ")";
}

std::string UnaryOperation::operation_symbol() const {
    return "unary";
}

double UnaryMinus::operation(double value) const {
    return -value;
}

std::string UnaryMinus::operation_symbol() const {
    return "-";
}



// BinaryOperation

BinaryOperation::BinaryOperation(
    std::unique_ptr<Node>&& left,
    std::unique_ptr<Node>&& right
):
    left(std::move(left)),
    right(std::move(right))
{}

double BinaryOperation::evaluate() const {
    return operation(left->evaluate(), right->evaluate());
}

std::string BinaryOperation::to_string() const {
    return "(" + left->to_string() + " " + operation_symbol() + " " + right->to_string() + ")";
}

std::string BinaryOperation::operation_symbol() const {
    return "binary";
}

double BinaryAdd::operation(double left, double right) const {
    return left + right;
}

std::string BinaryAdd::operation_symbol() const {
    return "+";
}

double BinarySub::operation(double left, double right) const {
    return left - right;
}

std::string BinarySub::operation_symbol() const {
    return "-";
}

double BinaryMul::operation(double left, double right) const {
    return left * right;
}

std::string BinaryMul::operation_symbol() const {
    return "*";
}

double BinaryRealDiv::operation(double left, double right) const {
    return left / right;
}

std::string BinaryRealDiv::operation_symbol() const {
    return "/";
}

double BinaryIntDiv::operation(double left, double right) const {
    double m = real_fmod(left, right);
    return std::round((left - m) / right);
}

std::string BinaryIntDiv::operation_symbol() const {
    return "div";
}

double BinaryMod::operation(double left, double right) const {
    return real_fmod(left, right);
}

std::string BinaryMod::operation_symbol() const {
    return "mod";
}

double BinaryPow::operation(double left, double right) const {
    return pow(left, right);
}

std::string BinaryPow::operation_symbol() const {
    return "^";
}



// Function

Function::Function(
    std::string_view name,
    std::vector<std::unique_ptr<Node>>&& args
)
try:
    name(name),
    args(std::move(args))
{}
catch (std::length_error& e) {
    throw; // TODO: exception
}

double Function::evaluate() const {
    std::vector<double> number_args;
    number_args.reserve(args.size());
    for (const auto& node : args) {
        number_args.push_back(node->evaluate());
    }

    if (
        auto it = std::ranges::lower_bound(
            FUNCTIONS,
            std::string_view(name),
            {},
            array_dict_projection<MathFunction>
        );
        it != FUNCTIONS.end() && it->first == name
    ) {
        return it->second(number_args);
    }

    throw UnknownFunctionException(name);
}

std::string Function::to_string() const {
    std::string result = "(func ";
    result += name;

    if (args.empty()) {
        result += "())";
        return result;
    }

    result += "(";
    result += args[0]->to_string();

    size_t args_size = args.size();

    for (size_t i = 1; i < args_size; i++) {
        result += ", ";
        result += args[i]->to_string();
    }

    result += "))";

    return result;
}
