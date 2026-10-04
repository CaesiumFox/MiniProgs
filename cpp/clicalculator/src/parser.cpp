#include "parser.hpp"

#include "exceptions.hpp"

Parser::Parser(const std::string& input):
    lexer(input)
{}

Parser::Parser(std::string&& input) noexcept:
    lexer(std::move(input))
{}

std::unique_ptr<Node> Parser::parse() {
    using enum Token::Category;
    
    auto expr = parse_expr();

    Token token_0 = lexer.peek();
    if (token_0.category != END_OF_INPUT) {
        throw UnexpectedException(token_0.get_range(), token_0.snippet, END_OF_INPUT);
    }
    
    return expr;
}

// expr_list -> expr (',' expr)*
std::vector<std::unique_ptr<Node>> Parser::parse_expr_list() {
    using enum Token::Category;

    std::vector<std::unique_ptr<Node>> buildup;
    auto expr = parse_expr();
    buildup.push_back(std::move(expr));
        
    while (true) {
        Token token_0 = lexer.peek();

        switch (token_0.category) {
        case COMMA: {
            lexer.advance();
            expr = parse_expr();
            buildup.push_back(std::move(expr));
            break;
        }
        default:
            return buildup;
        }
    }
    return buildup;
}

// expr -> term (('+' | '-') term)*
std::unique_ptr<Node> Parser::parse_expr() {
    using enum Token::Category;

    std::unique_ptr<Node> buildup = parse_term();

    while (true) {
        Token token_0 = lexer.peek();

        switch (token_0.category) {
        case PLUS: {
            lexer.advance();
            auto next = parse_term();
            auto range = buildup->get_range().sup(next->get_range());
            buildup = std::make_unique<BinaryAdd>(range, token_0.get_range(), std::move(buildup), std::move(next));
            break;
        }
        case MINUS: {
            lexer.advance();
            auto next = parse_term();
            auto range = buildup->get_range().sup(next->get_range());
            buildup = std::make_unique<BinarySub>(range, token_0.get_range(), std::move(buildup), std::move(next));
            break;
        }
        default:
            return buildup;
        }
    }
}

// term -> unary (('*' | '/' | 'div' | 'mod') unary)*
std::unique_ptr<Node> Parser::parse_term() {
    using enum Token::Category;

    std::unique_ptr<Node> buildup = parse_unary();

    while (true) {
        Token token_0 = lexer.peek();

        switch (token_0.category) {
        case STAR: {
            lexer.advance();
            auto next = parse_unary();
            auto range = buildup->get_range().sup(next->get_range());
            buildup = std::make_unique<BinaryMul>(range, token_0.get_range(), std::move(buildup), std::move(next));
            break;
        }
        case SLASH: {
            lexer.advance();
            auto next = parse_unary();
            auto range = buildup->get_range().sup(next->get_range());
            buildup = std::make_unique<BinaryRealDiv>(range, token_0.get_range(), std::move(buildup), std::move(next));
            break;
        }
        case KW_DIV: {
            lexer.advance();
            auto next = parse_unary();
            auto range = buildup->get_range().sup(next->get_range());
            buildup = std::make_unique<BinaryIntDiv>(range, token_0.get_range(), std::move(buildup), std::move(next));
            break;
        }
        case KW_MOD: {
            lexer.advance();
            auto next = parse_unary();
            auto range = buildup->get_range().sup(next->get_range());
            buildup = std::make_unique<BinaryMod>(range, token_0.get_range(), std::move(buildup), std::move(next));
            break;
        }
        default:
            return buildup;
        }
    }
}

// unary -> ('-' | '+')? power
std::unique_ptr<Node> Parser::parse_unary() {
    using enum Token::Category;

    Token token_0 = lexer.peek();
    switch (token_0.category) {
    case MINUS: {
        lexer.advance();
        auto power = parse_power();
        auto range = token_0.get_range().sup(power->get_range());
        return std::make_unique<UnaryMinus>(range, std::move(power));
    }
    case PLUS:
        lexer.advance();
        [[fallthrough]];
    default:
        return parse_power();
    }
}

// power -> unit ('^' unary)?
std::unique_ptr<Node> Parser::parse_power() {
    using enum Token::Category;

    auto unit = parse_unit();
    Token token_0 = lexer.peek();
    if (token_0.category == CIRCUMFLEX) {
        lexer.advance();
        auto unary = parse_unary();
        auto range = unit->get_range().sup(unary->get_range());
        return std::make_unique<BinaryPow>(range, token_0.get_range(), std::move(unit), std::move(unary));
    }
    return unit;
}

// unit -> '(' expr ')' | NUM | ID | ID '(' expr_list ')'
std::unique_ptr<Node> Parser::parse_unit() {
    using enum Token::Category;
    
    Token token_0 = lexer.get();
    switch (token_0.category) {
    case LEFT_PARENTHESIS: {
        auto subexpr = parse_expr();
        consume_token(RIGHT_PARENTHESIS);
        return subexpr;
    }
    case NUMBER: {
        return std::make_unique<NumberNode>(token_0.get_range(), token_0.snippet);
    }
    case ID: {
        Token token_1 = lexer.peek();
        if (token_1.category == LEFT_PARENTHESIS) {
            lexer.advance();
            auto list = parse_expr_list();
            auto closing = consume_token(RIGHT_PARENTHESIS);
            auto range = token_0.get_range().sup(closing.get_range());
            return std::make_unique<Function>(range, token_0.snippet, std::move(list));
        }
        return std::make_unique<IDNode>(token_0.get_range(), token_0.snippet);
    }
    default:
        throw UnexpectedException(token_0.get_range(), token_0.snippet, LEFT_PARENTHESIS, NUMBER, ID);
    }
}

Token Parser::consume_token(Token::Category category) {
    Token token = lexer.get();
    if (token.category != category) {
        throw UnexpectedException(token.get_range(), token.snippet, category);
    }
    return token;
}
