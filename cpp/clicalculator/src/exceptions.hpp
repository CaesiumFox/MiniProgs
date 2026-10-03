#pragma once
#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP

#include <format>
#include <stdexcept>

#include "token.hpp"

class UnexpectedException: public std::runtime_error {
public:
    template<std::same_as<Token::Category>... C>
    UnexpectedException(const Token& actual, C... expected):
        UnexpectedException(actual, { expected... })
    {}

    UnexpectedException(const Token& actual, const std::initializer_list<Token::Category>& expected);
};

class UnknownIDException: public std::runtime_error {
public:
    UnknownIDException(std::string_view snippet);
};

class UnknownFunctionException: public std::runtime_error {
public:
    UnknownFunctionException(std::string_view snippet);
};

class WrongFunctionArgumentCountException: public std::runtime_error {
public:
    WrongFunctionArgumentCountException(std::string_view func_name, size_t count);
};

class DivisonByZeroException: public std::runtime_error {
public:
    DivisonByZeroException();
};

class ArithmeticException: public std::runtime_error {
public:
    ArithmeticException(std::string_view func_name);
};

#endif // include guard
