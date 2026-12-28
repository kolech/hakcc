#ifndef _HAKCC_TOKEN_HPP_
#define _HAKCC_TOKEN_HPP_

#include <string>
#include <variant>

namespace hakcc {
namespace details {

struct Identifier {
    std::string value;

    friend bool operator==(const Identifier& lhs, const Identifier& rhs) { return lhs.value == rhs.value; }
    friend bool operator!=(const Identifier& lhs, const Identifier& rhs) { return !(lhs == rhs); }
};

struct IntegerConstant {
    std::string value;

    friend bool operator==(const IntegerConstant& lhs, const IntegerConstant& rhs) { return lhs.value == rhs.value; }
    friend bool operator!=(const IntegerConstant& lhs, const IntegerConstant& rhs) { return !(lhs == rhs); }
};

enum class Keyword { Int, Void, Return };
static inline const char* toString(Keyword keyword) {
  switch (keyword) {
  case Keyword::Int:
    return "int";
  case Keyword::Void:
    return "void";
  case Keyword::Return:
    return "return";
  default:
    return "unknown";
  }
}

enum class Symbol { LeftParen, RightParen, LeftBrace, RightBrace, Semicolon };
static inline const char* toString(Symbol symbol) {
  switch (symbol) {
  case Symbol::LeftParen:
    return "(";
  case Symbol::RightParen:
    return ")";
  case Symbol::LeftBrace:
    return "{";
  case Symbol::RightBrace:
    return "}";
  case Symbol::Semicolon:
    return ";";
  default:
    return "unknown";
  }
}

using Token = std::variant<Identifier, IntegerConstant, Keyword, Symbol>;

} // namespace details
} // namespace hakcc

#endif