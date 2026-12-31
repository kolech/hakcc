#ifndef _HAKCC_LEXER_HPP_
#define _HAKCC_LEXER_HPP_

#include "token.hpp"
#include <cctype>
#include <concepts>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

namespace hakcc {
namespace details {

template <typename I>
concept AsciiSequence = std::input_iterator<I> && std::same_as<char, std::iter_value_t<I>>;

template <AsciiSequence I, std::output_iterator<Token> O>
class Tokenizer {
  public:
    Tokenizer(I first, I last, O output) : m_first(first), m_last(last), m_output(output) {}
    bool tokenize();

  private:
    bool tokenize_integer_constant();
    bool tokenize_identifier();
    bool tokenize_symbol();
    void trim_leading_ws();
    static bool is_word(char c);
    void emit(const Token& token);

    I m_first;
    I m_last;
    O m_output;
};

template <AsciiSequence I, std::output_iterator<Token> O>
static inline bool tokenize(I first, I last, O output) {
  Tokenizer tokenizer{first, last, output};
  return tokenizer.tokenize();
}

template <AsciiSequence I, std::output_iterator<Token> O>
bool Tokenizer<I, O>::tokenize() {
  trim_leading_ws();
  if (m_first == m_last) {
    return false;
  }

  bool tokenized = true;
  while (m_first != m_last && tokenized) {
    char c = *m_first;
    if (std::isdigit(static_cast<unsigned char>(c))) {
      tokenized = tokenize_integer_constant();
    } else if (is_word(c)) {
      tokenized = tokenize_identifier();
    } else {
      tokenized = tokenize_symbol();
    }
    trim_leading_ws();
  }

  return tokenized;
}

template <AsciiSequence I, std::output_iterator<Token> O>
bool Tokenizer<I, O>::tokenize_integer_constant() {
  I it = m_first;
  while (it != m_last && std::isdigit(static_cast<unsigned char>(*it))) {
    ++it;
  }

  if (it != m_last && std::isalpha(static_cast<unsigned char>(*it))) {
    return false;
  }

  std::string raw_number{m_first, it};
  emit(IntegerConstant{std::move(raw_number)});
  m_first = it;
  return true;
}

template <AsciiSequence I, std::output_iterator<Token> O>
bool Tokenizer<I, O>::tokenize_identifier() {
  I it = m_first;
  while (it != m_last && is_word(*it)) {
    ++it;
  }

  std::string identifier{m_first, it};
  auto symbols_it = keywords.find(identifier);
  if (symbols_it != keywords.end()) {
    emit(symbols_it->second);
  } else {
    emit(Identifier{identifier});
  }

  m_first = it;
  return true;
}

template <AsciiSequence I, std::output_iterator<Token> O>
bool Tokenizer<I, O>::tokenize_symbol() {
  const static size_t max_symbol_length = 3;
  I end = m_first;
  I longest_end = m_first;
  std::string symbol;
  std::string longest_match;

  for (size_t i = 0; i < max_symbol_length && end != m_last; ++i) {
    symbol.push_back(*end);
    ++end;

    if (symbols.find(symbol) != symbols.end()) {
      longest_match = symbol;
      longest_end = end;
    }
  }

  if (longest_match.empty()) {
    return false;
  }

  emit(symbols.at(longest_match));
  m_first = longest_end;
  return true;
}

template <AsciiSequence I, std::output_iterator<Token> O>
void Tokenizer<I, O>::trim_leading_ws() {
  while (m_first != m_last && std::isspace(static_cast<unsigned char>(*m_first))) {
    ++m_first;
  }
}

template <AsciiSequence I, std::output_iterator<Token> O>
bool Tokenizer<I, O>::is_word(char c) {
  const unsigned char value = static_cast<unsigned char>(c);
  return std::isalpha(value) || std::isdigit(value) || c == '_';
}

template <AsciiSequence I, std::output_iterator<Token> O>
void Tokenizer<I, O>::emit(const Token& token) {
  *m_output = token;
  ++m_output;
}

} // namespace details
} // namespace hakcc

#endif