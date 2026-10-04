#include "token.hpp"

#include <iomanip>
#include <string>
#include <sstream>
#include <type_traits>

namespace {
    template<typename T>
    constexpr T min(T a, T b) {
        return a < b ? a : b;
    }

    template<typename T>
    constexpr T max(T a, T b) {
        return a < b ? b : a;
    }
}

Range Range::sup(this const Range& lhs, const Range& rhs) noexcept {
    return Range{
        .pos = min(lhs.pos, rhs.pos),
        .len = max(lhs.pos + lhs.len, rhs.pos + rhs.len) - min(lhs.pos, rhs.pos)
    };
}

bool Token::operator == (const Token&) const = default;

Range Token::get_range() const noexcept {
    return Range{
        .pos = position,
        .len = snippet.size()
    };
}

std::string Token::to_string() const {
    std::ostringstream out;
    out
        << "Token{"
        << category_name(category)
        << ","
        << position
        << ","
        << snippet.size()
        << ","
        << std::quoted(snippet)
        << "}"
    ;
    return out.str();
}

const std::string_view Token::category_name(Token::Category category) noexcept {
    switch (category) {
    case ERROR: return "ERROR";
    case END_OF_INPUT: return "END_OF_INPUT";
    case LEFT_PARENTHESIS: return "LEFT_PARENTHESIS";
    case RIGHT_PARENTHESIS: return "RIGHT_PARENTHESIS";
    case PLUS: return "PLUS";
    case MINUS: return "MINUS";
    case STAR: return "STAR";
    case SLASH: return "SLASH";
    case CIRCUMFLEX: return "CIRCUMFLEX";
    case COMMA: return "COMMA";
    case KW_DIV: return "KW_DIV";
    case KW_MOD: return "KW_MOD";
    case NUMBER: return "NUMBER";
    case ID: return "ID";
    case INVALID_ALNUM: return "INVALID_ALNUM";
    default: return "_UNKNOWN_";
    }
}

const std::string_view Token::category_symbol(Token::Category category) noexcept {
    switch (category) {
    case ERROR: return "<error>";
    case END_OF_INPUT: return "<end>";
    case LEFT_PARENTHESIS: return "'('";
    case RIGHT_PARENTHESIS: return "')'";
    case PLUS: return "'+'";
    case MINUS: return "'-'";
    case STAR: return "'*'";
    case SLASH: return "'/'";
    case CIRCUMFLEX: return "'^'";
    case COMMA: return "','";
    case KW_DIV: return "'div'";
    case KW_MOD: return "'mod'";
    case NUMBER: return "<number>";
    case ID: return "<id>";
    case INVALID_ALNUM: return "<invalid alphanumeric>";
    default: return "<unknown>";
    }

}
