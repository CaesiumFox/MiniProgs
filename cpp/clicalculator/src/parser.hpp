#pragma once
#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>

#include "ast.hpp"
#include "lexer.hpp"

/**
 * Grammar:
 * - expr_list -> expr (',' expr)*
 * - expr -> term (('+' | '-') term)*
 * - term -> unary (('*' | '/' | 'div' | 'mod') unary)*
 * - unary -> ('-' | '+')? power
 * - power -> unit ('^' unary)?
 * - unit -> '(' expr ')' | NUM | ID | ID '(' expr_list ')'
 */
class Parser {
public:
    Parser(const std::string& input);
    Parser(std::string&& input) noexcept;

    std::unique_ptr<Node> parse();

private:
    Lexer lexer;

    std::vector<std::unique_ptr<Node>> parse_expr_list();
    std::unique_ptr<Node> parse_expr();
    std::unique_ptr<Node> parse_term();
    std::unique_ptr<Node> parse_unary();
    std::unique_ptr<Node> parse_power();
    std::unique_ptr<Node> parse_unit();

    Token consume_token(Token::Category category);
};

#endif // include guard
