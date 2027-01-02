#ifndef _HAKCC_LEXER_HPP_
#define _HAKCC_LEXER_HPP_

#include "builtin_tokens.hpp"
#include "exceptions.hpp"
#include "token.hpp"
#include <cctype>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

namespace hakcc {
namespace details {

template <typename I>
concept AsciiSequence = std::input_iterator<I> && std::same_as<char, std::iter_value_t<I>>;

template <typename T, AsciiSequence I, std::output_iterator<Token> O>
class Tokenizer {
  public:
    Tokenizer(const T& builtinTokens, I first, I last, O output)
        : m_builtinTokens(builtinTokens), m_first(first), m_last(last), m_output(output) {}
    void tokenize();

  private:
    void tokenize_integer_constant();
    void tokenize_identifier();
    void tokenize_symbol();
    void trim_leading_ws();
    static bool is_word(char c);
    void emit(const Token& token);

    const T& m_builtinTokens;
    I m_first;
    I m_last;
    O m_output;
    std::size_t m_position = 0;
};

template <typename T, AsciiSequence I, std::output_iterator<Token> O>
static inline void tokenize(const T& builtinTokens, I first, I last, O output) {
  Tokenizer tokenizer{builtinTokens, first, last, output};
  tokenizer.tokenize();
}

template <typename T, AsciiSequence I, std::output_iterator<Token> O>
void Tokenizer<T, I, O>::tokenize() {
  trim_leading_ws();
  while (m_first != m_last) {
    char c = *m_first;
    if (std::isdigit(static_cast<unsigned char>(c))) {
      tokenize_integer_constant();
    } else if (is_word(c)) {
      tokenize_identifier();
    } else {
      tokenize_symbol();
    }
    trim_leading_ws();
  }
}

template <typename T, AsciiSequence I, std::output_iterator<Token> O>
void Tokenizer<T, I, O>::tokenize_integer_constant() {
  I it = m_first;
  std::size_t length = 0;
  while (it != m_last && std::isdigit(static_cast<unsigned char>(*it))) {
    ++it;
    ++length;
  }

  if (it != m_last && std::isalpha(static_cast<unsigned char>(*it))) {
    throw InvalidToken(m_position + length, "Invalid suffix on integer constant");
  }

  std::string raw_number{m_first, it};
  emit(IntegerConstant{std::move(raw_number)});
  m_first = it;
  m_position += length;
}

template <typename T, AsciiSequence I, std::output_iterator<Token> O>
void Tokenizer<T, I, O>::tokenize_identifier() {
  I it = m_first;
  std::size_t length = 0;
  while (it != m_last && is_word(*it)) {
    ++it;
    ++length;
  }

  std::string identifier{m_first, it};
  const auto builtinToken = m_builtinTokens.get(identifier);
  if (builtinToken.has_value()) {
    emit(builtinToken.value());
  } else {
    emit(Identifier{identifier});
  }

  m_first = it;
  m_position += length;
}

template <typename T, AsciiSequence I, std::output_iterator<Token> O>
void Tokenizer<T, I, O>::tokenize_symbol() {
  const static size_t max_symbol_length = 3;
  I end = m_first;
  I longest_end = m_first;
  std::size_t longest_length = 0;
  std::string symbol;
  std::optional<Token> longest_token;

  for (size_t i = 0; i < max_symbol_length && end != m_last; ++i) {
    symbol.push_back(*end);
    ++end;

    auto builtinToken = m_builtinTokens.get(symbol);
    if (builtinToken.has_value()) {
      longest_end = end;
      longest_length = i + 1;
      longest_token = std::move(builtinToken);
    }
  }

  if (!longest_token.has_value()) {
    throw InvalidToken(m_position, "Unrecognized token '" + std::string(1, *m_first) + "'");
  }

  emit(longest_token.value());
  m_first = longest_end;
  m_position += longest_length;
}

template <typename T, AsciiSequence I, std::output_iterator<Token> O>
void Tokenizer<T, I, O>::trim_leading_ws() {
  while (m_first != m_last && std::isspace(static_cast<unsigned char>(*m_first))) {
    ++m_first;
    ++m_position;
  }
}

template <typename T, AsciiSequence I, std::output_iterator<Token> O>
bool Tokenizer<T, I, O>::is_word(char c) {
  const unsigned char value = static_cast<unsigned char>(c);
  return std::isalpha(value) || std::isdigit(value) || c == '_';
}

template <typename T, AsciiSequence I, std::output_iterator<Token> O>
void Tokenizer<T, I, O>::emit(const Token& token) {
  *m_output = token;
  ++m_output;
}

} // namespace details
} // namespace hakcc

#endif