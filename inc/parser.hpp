#ifndef _HAKCC_PARSER_HPP_
#define _HAKCC_PARSER_HPP_

#include "exceptions.hpp"
#include "program.hpp"
#include "token.hpp"
#include <concepts>
#include <iterator>

namespace hakcc {
namespace details {

template <typename I, typename T>
concept input_iterator_of = std::input_iterator<I> && std::same_as<std::iter_value_t<I>, T>;

template <input_iterator_of<Token> It>
class Parser {
  public:
    Parser(It first, It last) : m_first(first), m_last(last) {}
    Program parse();

    Function parse_function();
    Expression parse_exp();
    IntegerConstantExp parse_int_const_expr();
    Statement parse_stmt();
    ReturnStatement parse_return_stmt();

  private:
    Token consume(const Token& expected_token);

    It m_first;
    It m_last;
    std::size_t m_position{0};
};

template <input_iterator_of<Token> It>
static inline Program parse(It first, It last) {
  Parser parser{first, last};
  return parser.parse();
}

template <typename It>
Program Parser<It>::parse() {
  return Program{parse_function()};
}

template <typename It>
Function Parser<It>::parse_function() {
  consume(Keyword::Int);
  Token identifier_token = consume(Identifier{""});
  consume(Symbol::LeftParen);
  consume(Keyword::Void);
  consume(Symbol::RightParen);
  consume(Symbol::LeftBrace);
  Statement stmt = parse_stmt();
  consume(Symbol::RightBrace);

  return Function{std::move(std::get<Identifier>(identifier_token).value), std::move(stmt)};
}

template <typename It>
Statement Parser<It>::parse_stmt() {
  // recursive descent with backtracking
  try {
    return parse_return_stmt();
  } catch (const UnexpectedToken&) {
    // try another type of expression;
  }
}

template <typename It>
ReturnStatement Parser<It>::parse_return_stmt() {
  consume(Keyword::Return);
  ReturnStatement stmt{parse_exp()};
  consume(Symbol::Semicolon);
  return stmt;
};

template <typename It>
Expression Parser<It>::parse_exp() {
  // recursive descent with backtracking
  try {
    return parse_int_const_expr();
  } catch (const UnexpectedToken&) {
    // try another type of expression;
  }
}

template <typename It>
IntegerConstantExp Parser<It>::parse_int_const_expr() {
  Token token = consume(IntegerConstant{""});
  return IntegerConstantExp{std::stoi(std::get<IntegerConstant>(token).value)};
}

struct TokenMatcher {
    const Token& expected;
    bool operator()(const Identifier&) const { return std::holds_alternative<Identifier>(expected); }
    bool operator()(const IntegerConstant&) const { return std::holds_alternative<IntegerConstant>(expected); }
    bool operator()(Symbol found) const {
      return std::holds_alternative<Symbol>(expected) && std::get<Symbol>(expected) == found;
    }
    bool operator()(Keyword found) const {
      return std::holds_alternative<Keyword>(expected) && std::get<Keyword>(expected) == found;
    }
};

static inline bool equals(const Token& expected_token, const Token& found) {
  return std::visit(TokenMatcher{expected_token}, found);
}

template <typename It>
Token Parser<It>::consume(const Token& expected_token) {
  if (m_first == m_last) {
    std::runtime_error("no more tokens");
  }

  const Token found = *m_first;
  if (!equals(expected_token, found)) {
    throw UnexpectedToken(m_position, expected_token, found, "");
  }

  ++m_first;
  ++m_position;

  return found;
}

} // namespace details
} // namespace hakcc
#endif // _HAKCC_PARSER_HPP_