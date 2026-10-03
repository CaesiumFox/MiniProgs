#include "lexer.hpp"

#include <array>

using std::literals::operator ""sv;

const auto SIMIPLE_TOKENS = std::to_array<std::pair<std::string_view, Token::Category>>({
    { "("sv,   Token::LEFT_PARENTHESIS  },
    { ")"sv,   Token::RIGHT_PARENTHESIS },
    { "+"sv,   Token::PLUS              },
    { "-"sv,   Token::MINUS             },
    { "*"sv,   Token::STAR              },
    { "/"sv,   Token::SLASH             },
    { "^"sv,   Token::CIRCUMFLEX        },
    { ","sv,   Token::COMMA             },
});

Lexer::Lexer(const std::string& input):
    input(input),
    cursor(0)
{}

Lexer::Lexer(std::string&& input) noexcept:
    input(std::move(input)),
    cursor(0)
{}

void Lexer::reset() noexcept {
    cursor = 0;
    buffer.clear();
}

void Lexer::advance(size_t offset) noexcept {
    while (offset > 0 && buffer.size() > 0) {
        buffer.pop_front();
        offset--;
    }
    while (offset > 0) {
        Token token = lex(cursor);
        cursor = token.position + token.snippet.size();
        offset--;
    }
}

Token Lexer::get() noexcept {
    if (buffer.size() > 0) {
        Token retval = buffer.front();
        buffer.pop_front();
        return retval;
    }
    Token token = lex(cursor);
    cursor = token.position + token.snippet.size();
    return token;
}

Token Lexer::peek(size_t offset) noexcept(false) {
    if (offset < buffer.size()) {
        return buffer[offset];
    }

    while (offset >= buffer.size()) {
        Token token = lex(cursor);
        buffer.push_back(token);
        cursor = token.position + token.snippet.size();
    }

    return buffer.back();
}

Token Lexer::lex(size_t cursor) const noexcept {
    cursor = skip_whitespaces(cursor);

    if (check_end(cursor)) {
        return Token{
            .category = Token::END_OF_INPUT,
            .position = cursor,
            .snippet{}
        };
    }

    if (size_t scanned_size = check_alnum(cursor); scanned_size > 0) {
        auto snippet = std::string_view(input).substr(cursor, scanned_size);
        return Token {
            .category = categorize_alnum(snippet),
            .position = cursor,
            .snippet = snippet
        };
    }

    for (const auto& [model, category] : SIMIPLE_TOKENS) {
        if (size_t scanned_size = check_simple_token(cursor, model); scanned_size > 0) {
            return Token {
                .category = category,
                .position = cursor,
                .snippet = std::string_view(input).substr(cursor, scanned_size)
            };
        }
    }

    return Token{
        .category = Token::ERROR,
        .position = cursor,
        .snippet = std::string_view(input).substr(cursor, 1)
    };
}

namespace {
    inline bool is_whitespace(char c) noexcept {
        return c == ' ' || c == '\n' || c == '\t';
    }

    inline bool is_alpha(char c) noexcept {
        return
            (c >= 'a' && c <= 'z')
            || (c >= 'A' && c <= 'Z')
            || c == '_'
        ;
    }

    inline bool is_digit(char c) noexcept {
        return c >= '0' && c <= '9';
    }

    inline bool is_alnum(char c) noexcept {
        return is_alpha(c) || is_digit(c);
    }

    inline bool is_number_separator(char c) noexcept {
        return c == '.';
    }
} // anonymous namespace

size_t Lexer::skip_whitespaces(size_t cursor) const noexcept {
    while (cursor < input.size() && is_whitespace(input[cursor])) {
        cursor++;
    }
    return cursor;
}

size_t Lexer::check_simple_token(size_t cursor, std::string_view model) const noexcept {
    size_t size_left = input.size() - cursor;
    size_t size_model = model.size();
    
    if (size_left < size_model) {
        return 0;
    }

    for (size_t i = 0; i < size_model; i++) {
        if (model[i] != input[cursor + i]) {
            return 0;
        }
    }

    return size_model;
}

size_t Lexer::check_alnum(size_t cursor) const noexcept {
    size_t input_size = input.size();
    
    char c = input[cursor];

    if (!is_alnum(c)) {
        return 0;
    }

    bool allow_number_separator = is_digit(c);

    size_t id_size = 1;

    for (size_t i = cursor + 1; i < input_size; i++, id_size++) {
        c = input[i];

        if (is_number_separator(c)) {
            if (allow_number_separator) { // eat all decimal separators
                continue;
            }
            break;
        }

        if (!is_alnum(c)) {
            break;
        }
    }

    return id_size;
}

Token::Category Lexer::categorize_alnum(std::string_view snippet) const noexcept {
    // guaranteed that snippet is either [_a-zA-Z][_a-zA-Z0-9]+ or [0-9][\._a-zA-Z0-9]+

    if (snippet.empty()) {
        return Token::INVALID_ALNUM;
    }

    if (snippet == "div"sv) {
        return Token::KW_DIV;
    }

    if (snippet == "mod"sv) {
        return Token::KW_MOD;
    }

    if (is_alpha(snippet[0])) { // candidate for ID: [_a-zA-Z][_a-zA-Z0-9]*
        return Token::ID;
    }

    // candidate for NUMBER: [0-9][\._a-zA-Z0-9]+

    size_t separators_count = 0;
    size_t digital_part_size = 1;
    for (size_t i = 1; i < snippet.size(); i++, digital_part_size++) {
        char c = snippet[i];

        if (is_number_separator(c)) {
            separators_count++;
            continue;
        }

        if (!is_digit(c)) {
            break;
        }
    }

    if (separators_count > 1) {
        return Token::INVALID_ALNUM;
    }

    // For potential future implementation of complex numbers
    auto suffix = snippet.substr(digital_part_size);

    if (suffix.empty()) {
        return Token::NUMBER;
    }

    return Token::INVALID_ALNUM;
}

bool Lexer::check_end(size_t cursor) const noexcept {
    return cursor >= input.size();
}
