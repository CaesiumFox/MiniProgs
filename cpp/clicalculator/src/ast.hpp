#pragma once
#ifndef AST_HPP
#define AST_HPP

#include <memory>
#include <string_view>
#include <vector>

#include "token.hpp"

class Node {
public:
    Node(const Range& range) noexcept;
    virtual ~Node() noexcept;
    virtual double evaluate() const = 0;
    virtual std::string to_string() const;
    Range get_range() const noexcept;
private:
    Range range;
};

class IDNode final: public Node {
public:
    IDNode(const Range& range, std::string_view snippet);
    virtual double evaluate() const override;
    virtual std::string to_string() const override;
private:
    std::string id;
};

class NumberNode final: public Node {
public:
    NumberNode(const Range& range, std::string_view snippet);
    virtual double evaluate() const override;
    virtual std::string to_string() const override;
private:
    std::string value;
};

class UnaryOperation: public Node {
public:
    UnaryOperation(const Range& range, std::unique_ptr<Node>&& subexpr);
    virtual double evaluate() const final override;
    virtual std::string to_string() const final override;

protected:
    virtual double operation(double value) const = 0;
    virtual std::string operation_symbol() const;

private:
    std::unique_ptr<Node> subexpr;
};

class UnaryMinus final: public UnaryOperation {
public:
    using UnaryOperation::UnaryOperation;

protected:
    virtual double operation(double value) const final override;
    virtual std::string operation_symbol() const final override;
};

class BinaryOperation: public Node {
public:
    BinaryOperation(
        const Range& range,
        const Range& op_range,
        std::unique_ptr<Node>&& left,
        std::unique_ptr<Node>&& right
    );
    virtual double evaluate() const final override;
    virtual std::string to_string() const final override;
    Range get_op_range() const;

protected:
    virtual double operation(double left, double right) const = 0;
    virtual std::string operation_symbol() const;

private:
    Range op_range;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
};

class BinaryAdd final: public BinaryOperation {
public:
    using BinaryOperation::BinaryOperation;

protected:
    virtual double operation(double left, double right) const final override;
    virtual std::string operation_symbol() const final override;
};

class BinarySub final: public BinaryOperation {
public:
    using BinaryOperation::BinaryOperation;

protected:
    virtual double operation(double left, double right) const final override;
    virtual std::string operation_symbol() const final override;
};

class BinaryMul final: public BinaryOperation {
public:
    using BinaryOperation::BinaryOperation;

protected:
    virtual double operation(double left, double right) const final override;
    virtual std::string operation_symbol() const final override;
};

class BinaryRealDiv final: public BinaryOperation {
public:
    using BinaryOperation::BinaryOperation;

protected:
    virtual double operation(double left, double right) const final override;
    virtual std::string operation_symbol() const final override;
};

class BinaryIntDiv final: public BinaryOperation {
public:
    using BinaryOperation::BinaryOperation;

protected:
    virtual double operation(double left, double right) const final override;
    virtual std::string operation_symbol() const final override;
};

class BinaryMod final: public BinaryOperation {
public:
    using BinaryOperation::BinaryOperation;

protected:
    virtual double operation(double left, double right) const final override;
    virtual std::string operation_symbol() const final override;
};

class BinaryPow final: public BinaryOperation {
public:
    using BinaryOperation::BinaryOperation;

protected:
    virtual double operation(double left, double right) const final override;
    virtual std::string operation_symbol() const final override;
};

class Function final: public Node {
public:
    Function(const Range& range, std::string_view name, std::vector<std::unique_ptr<Node>>&& args);

    template<std::derived_from<Node>... T>
    Function(const Range& range, std::string_view name, std::unique_ptr<T>&&... args):
        Node(range),
        name(name)
    {
        std::vector<std::unique_ptr<Node>> result;
        (result.push_back(std::move(args)), ...);
        this->args = std::move(result);
    }

    virtual double evaluate() const final override;
    virtual std::string to_string() const final override;

private:
    std::string name;
    std::vector<std::unique_ptr<Node>> args;
};

#endif // include guard
