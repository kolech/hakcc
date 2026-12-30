#ifndef HAKCC_SYMBOL_HPP_
#define HAKCC_SYMBOL_HPP_

#include <string>
#include <unordered_map>

namespace hakcc {
namespace details {

enum class Symbol {
  LeftBracket,
  RightBracket,
  LeftParen,
  RightParen,
  LeftBrace,
  RightBrace,
  Dot,
  Arrow,
  Increment,
  Decrement,
  Ampersand,
  Asterisk,
  Plus,
  Minus,
  Tilde,
  Exclamation,
  Slash,
  Percent,
  LeftShift,
  RightShift,
  LessThan,
  GreaterThan,
  LessEqual,
  GreaterEqual,
  Equal,
  NotEqual,
  Caret,
  Pipe,
  LogicalAnd,
  LogicalOr,
  Question,
  Colon,
  Semicolon,
  Ellipsis,
  Assign,
  MultiplyAssign,
  DivideAssign,
  ModuloAssign,
  AddAssign,
  SubtractAssign,
  LeftShiftAssign,
  RightShiftAssign,
  AndAssign,
  XorAssign,
  OrAssign,
  Comma
};

static inline const char* toString(Symbol symbol) {
  switch (symbol) {
  case Symbol::LeftBracket:
    return "[";
  case Symbol::RightBracket:
    return "]";
  case Symbol::LeftParen:
    return "(";
  case Symbol::RightParen:
    return ")";
  case Symbol::LeftBrace:
    return "{";
  case Symbol::RightBrace:
    return "}";
  case Symbol::Dot:
    return ".";
  case Symbol::Arrow:
    return "->";
  case Symbol::Increment:
    return "++";
  case Symbol::Decrement:
    return "--";
  case Symbol::Ampersand:
    return "&";
  case Symbol::Asterisk:
    return "*";
  case Symbol::Plus:
    return "+";
  case Symbol::Minus:
    return "-";
  case Symbol::Tilde:
    return "~";
  case Symbol::Exclamation:
    return "!";
  case Symbol::Slash:
    return "/";
  case Symbol::Percent:
    return "%";
  case Symbol::LeftShift:
    return "<<";
  case Symbol::RightShift:
    return ">>";
  case Symbol::LessThan:
    return "<";
  case Symbol::GreaterThan:
    return ">";
  case Symbol::LessEqual:
    return "<=";
  case Symbol::GreaterEqual:
    return ">=";
  case Symbol::Equal:
    return "==";
  case Symbol::NotEqual:
    return "!=";
  case Symbol::Caret:
    return "^";
  case Symbol::Pipe:
    return "|";
  case Symbol::LogicalAnd:
    return "&&";
  case Symbol::LogicalOr:
    return "||";
  case Symbol::Question:
    return "?";
  case Symbol::Colon:
    return ":";
  case Symbol::Semicolon:
    return ";";
  case Symbol::Ellipsis:
    return "...";
  case Symbol::Assign:
    return "=";
  case Symbol::MultiplyAssign:
    return "*=";
  case Symbol::DivideAssign:
    return "/=";
  case Symbol::ModuloAssign:
    return "%=";
  case Symbol::AddAssign:
    return "+=";
  case Symbol::SubtractAssign:
    return "-=";
  case Symbol::LeftShiftAssign:
    return "<<=";
  case Symbol::RightShiftAssign:
    return ">>=";
  case Symbol::AndAssign:
    return "&=";
  case Symbol::XorAssign:
    return "^=";
  case Symbol::OrAssign:
    return "|=";
  case Symbol::Comma:
    return ",";
  default:
    return "unknown";
  }
}

inline const std::unordered_map<std::string, Symbol> symbols{{"[", Symbol::LeftBracket},
                                                             {"<:", Symbol::LeftBracket},
                                                             {"]", Symbol::RightBracket},
                                                             {":>", Symbol::RightBracket},
                                                             {"(", Symbol::LeftParen},
                                                             {")", Symbol::RightParen},
                                                             {"{", Symbol::LeftBrace},
                                                             {"<%", Symbol::LeftBrace},
                                                             {"}", Symbol::RightBrace},
                                                             {"%>", Symbol::RightBrace},
                                                             {".", Symbol::Dot},
                                                             {"->", Symbol::Arrow},
                                                             {"++", Symbol::Increment},
                                                             {"--", Symbol::Decrement},
                                                             {"&", Symbol::Ampersand},
                                                             {"*", Symbol::Asterisk},
                                                             {"+", Symbol::Plus},
                                                             {"-", Symbol::Minus},
                                                             {"~", Symbol::Tilde},
                                                             {"!", Symbol::Exclamation},
                                                             {"/", Symbol::Slash},
                                                             {"%", Symbol::Percent},
                                                             {"<<", Symbol::LeftShift},
                                                             {">>", Symbol::RightShift},
                                                             {"<", Symbol::LessThan},
                                                             {">", Symbol::GreaterThan},
                                                             {"<=", Symbol::LessEqual},
                                                             {">=", Symbol::GreaterEqual},
                                                             {"==", Symbol::Equal},
                                                             {"!=", Symbol::NotEqual},
                                                             {"^", Symbol::Caret},
                                                             {"|", Symbol::Pipe},
                                                             {"&&", Symbol::LogicalAnd},
                                                             {"||", Symbol::LogicalOr},
                                                             {"?", Symbol::Question},
                                                             {":", Symbol::Colon},
                                                             {";", Symbol::Semicolon},
                                                             {"...", Symbol::Ellipsis},
                                                             {"=", Symbol::Assign},
                                                             {"*=", Symbol::MultiplyAssign},
                                                             {"/=", Symbol::DivideAssign},
                                                             {"%=", Symbol::ModuloAssign},
                                                             {"+=", Symbol::AddAssign},
                                                             {"-=", Symbol::SubtractAssign},
                                                             {"<<=", Symbol::LeftShiftAssign},
                                                             {">>=", Symbol::RightShiftAssign},
                                                             {"&=", Symbol::AndAssign},
                                                             {"^=", Symbol::XorAssign},
                                                             {"|=", Symbol::OrAssign},
                                                             {",", Symbol::Comma}};

} // namespace details
} // namespace hakcc

#endif // HAKCC_SYMBOL_HPP_
