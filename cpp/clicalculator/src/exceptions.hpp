#pragma once
#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP

#include <format>
#include <stdexcept>

#include "token.hpp"

class CalculatorException: public std::runtime_error {
public:
    CalculatorException(const Range& range, const std::string& message);
    Range get_range() const noexcept;
    // does NOT end with '\n', but may have '\n' inside
    virtual std::string render_pretty(const std::string& input, const std::string& indent = "") const;
private:
    Range range;
};

class UnexpectedException: public CalculatorException {
public:
    template<std::same_as<Token::Category>... C>
    UnexpectedException(const Range& range, const std::string_view actual, C... expected):
        UnexpectedException(range, actual, { expected... })
    {}

    UnexpectedException(
        const Range& range,
        const std::string_view actual,
        const std::initializer_list<Token::Category>& expected
    );
};

class UnknownIDException: public CalculatorException {
public:
    UnknownIDException(const Range& range, const std::string_view snippet);
};

class UnknownFunctionException: public CalculatorException {
public:
    UnknownFunctionException(const Range& range, const std::string_view snippet);
};

class ParseNumberException: public CalculatorException {
public:
    ParseNumberException(const Range& range, const std::string_view snippet);
};

class WrongFunctionArgumentCountException: public CalculatorException {
public:
    WrongFunctionArgumentCountException(const Range& range, const std::string_view func_name, size_t count);
};

class DivisonByZeroException: public CalculatorException {
public:
    DivisonByZeroException(const Range& range, const size_t slash_pos);
    virtual std::string render_pretty(const std::string& input, const std::string& indent = "") const override;
private:
    size_t slash_pos;
};

class ArithmeticException: public CalculatorException {
public:
    ArithmeticException(const Range& range, const std::string_view func_name);
};

#endif // include guard
