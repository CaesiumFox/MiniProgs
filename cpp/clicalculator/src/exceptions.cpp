#include "exceptions.hpp"

namespace {
    constexpr std::string or_list(const std::initializer_list<Token::Category>& expected) {
        const size_t size = expected.size();

        if (size == 0) {
            return "none";
        }

        if (size == 1) {
            return std::string(Token::category_symbol(*expected.begin()));
        }

        if (size == 2) {
            return
                std::string(Token::category_symbol(*expected.begin()))
                + " or "
                + std::string(Token::category_symbol(*expected.end()));
        }

        auto it = expected.begin();
        auto last = expected.end() - 1;
        std::string buildup = std::string(Token::category_symbol(*it));
        it++;
        for (; it != last; it++) {
            buildup += ", ";
            buildup += Token::category_symbol(*it);
        }
        buildup += ", or ";
        buildup += Token::category_symbol(*last);
        return buildup;
    }

    constexpr char to_hexadecimal(int value) {
        if (value >= 0 && value <= 9) {
            return value + '0';
        }
        if (value >= 10 && value <= 15) {
            return value - 10 + 'a';
        }
        return '#';
    }

    constexpr std::string quote(const std::string_view str) {
        std::string buildup = "\"";
        for (char c: str) {
            switch (c) {
            case '\0': buildup += R"(\0)"; continue;
            case '\a': buildup += R"(\a)"; continue;
            case '\b': buildup += R"(\b)"; continue;
            case '\t': buildup += R"(\t)"; continue;
            case '\n': buildup += R"(\n)"; continue;
            case '\v': buildup += R"(\v)"; continue;
            case '\f': buildup += R"(\f)"; continue;
            case '\r': buildup += R"(\r)"; continue;
            case '\e': buildup += R"(\e)"; continue;
            case '\"': buildup += R"(\")"; continue;
            }
            if (c >= ' ' && c <= '~') {
                buildup += c;
                continue;
            }
            buildup += "\\x";
            buildup += to_hexadecimal((c >> 4) & 0xf);
            buildup += to_hexadecimal(c & 0xf);
        }
        buildup += "\"";
        return buildup;
    }
}

UnexpectedException::UnexpectedException(
    const Token& actual,
    const std::initializer_list<Token::Category>& expected
):
    runtime_error(std::format(
        "At {}: expected {}, but got {}",
        actual.position,
        or_list(expected),
        quote(actual.snippet)
    ))
{}

UnknownIDException::UnknownIDException(std::string_view snippet):
    runtime_error(std::format(
        "Unknown id: {}",
        quote(snippet)
    ))
{}

UnknownFunctionException::UnknownFunctionException(std::string_view snippet):
    runtime_error(std::format(
        "Unknown function: {}",
        quote(snippet)
    ))
{}

WrongFunctionArgumentCountException::WrongFunctionArgumentCountException(std::string_view func_name, size_t count):
    runtime_error(std::format(
        "Wrong number of arguments ({}) provided to function {}",
        count,
        func_name
    ))
{}

DivisonByZeroException::DivisonByZeroException():
    runtime_error("Division by zero")
{}

ArithmeticException::ArithmeticException(std::string_view func_name):
    runtime_error(std::format(
        "Function {} failed",
        func_name
    ))
{}
