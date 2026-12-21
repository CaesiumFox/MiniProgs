#include "exceptions.hpp"

#include "options.hpp"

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



CalculatorException::CalculatorException(const Range& range, const std::string& message):
    runtime_error(message),
    range(range)
{}

Range CalculatorException::get_range() const noexcept {
    return range;
}

std::string CalculatorException::render_pretty(const std::string& input, const std::string& indent) const {
    auto color = Options::get_options().color();
    
    std::string buildup;
    buildup += indent;
    buildup += input;
    buildup += '\n';
    buildup += indent;
    if (color) {
        buildup += "\e[31m";
    }
    for (size_t i = 0; i < range.pos; i++) {
        buildup += ' ';
    }
    buildup += '^';
    for (size_t i = 1; i < range.len; i++) {
        buildup += '~';
    }
    if (color) {
        buildup += "\e[m";
    }
    return buildup;
}



UnexpectedException::UnexpectedException(
    const Range& range,
    const std::string_view actual,
    const std::initializer_list<Token::Category>& expected
):
    CalculatorException(
        range,
        std::format(
            "At {}: expected {}, but got {}",
            range.pos,
            or_list(expected),
            quote(actual)
        )
    )
{}

UnknownIDException::UnknownIDException(
    const Range& range,
    const std::string_view snippet
):
    CalculatorException(
        range,
        std::format(
            "At {}: unknown id: {}",
            range.pos,
            quote(snippet)
        )
    )
{}

UnknownFunctionException::UnknownFunctionException(
    const Range& range,
    const std::string_view snippet
):
    CalculatorException(
        range,
        std::format(
            "At {}: unknown function: {}",
            range.pos,
            quote(snippet)
        )
    )
{}

ParseNumberException::ParseNumberException(
    const Range& range,
    const std::string_view snippet
):
    CalculatorException(
        range,
        std::format(
            "At {}: failed to parse number: {}",
            range.pos,
            quote(snippet)
        )
    )
{}

WrongFunctionArgumentCountException::WrongFunctionArgumentCountException(
    const Range& range,
    const std::string_view func_name,
    size_t count
):
    CalculatorException(
        range,
        std::format(
            "At {}: wrong number of arguments ({}) provided to function {}",
            range.pos,
            count,
            func_name
        )
    )
{}

DivisonByZeroException::DivisonByZeroException(
    const Range& range,
    size_t slash_pos
):
    CalculatorException(
        range,
        std::format(
            "At {}: division by zero",
            range.pos
        )
    ),
    slash_pos(slash_pos)
{}

std::string DivisonByZeroException::render_pretty(const std::string& input, const std::string& indent) const {
    auto color = Options::get_options().color();

    Range range = get_range();
    std::string buildup;
    buildup += indent;
    buildup += input;
    buildup += '\n';
    buildup += indent;
    size_t line_pos = 0;
    if (color) {
        buildup += "\e[31m";
    }
    for (size_t i = 0; i < range.pos; i++, line_pos++) {
        if (line_pos == slash_pos) {
            buildup += '^';
        }
        else {
            buildup += ' ';
        }
    }
    for (size_t i = 0; i < range.len; i++, line_pos++) {
        if (line_pos == slash_pos) {
            buildup += '^';
        }
        else {
            buildup += '~';
        }
    }
    if (color) {
        buildup += "\e[m";
    }
    return buildup;
}

ArithmeticException::ArithmeticException(
    const Range& range,
    const std::string_view func_name
):
    CalculatorException(
        range,
        std::format(
            "At {}: function {} failed",
            range.pos,
            func_name
        )
    )
{}
