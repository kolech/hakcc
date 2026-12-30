#ifndef _HAKCC_LEXER_HPP_
#define _HAKCC_LEXER_HPP_

#include "token.hpp"
#include <istream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace hakcc {
namespace details {

template <typename C = std::vector<Token>>
class Lexer {
  public:
    C tokenize(const std::string& input) {
      m_tokens.clear();
      std::istringstream iss{input};
      std::istream is{iss.rdbuf()};
      tokenize(iss);
      return m_tokens;
    }

  private:
    void tokenize(std::istream& iss) {
      bool tokenized = true;

      trim_ws(iss);
      while (iss && !iss.eof() && tokenized) {
        char c = iss.peek();

        if (std::isdigit(c)) {
          tokenized = tokenize_integer_constant(iss);
        } else if (is_word(c)) {
          tokenized = tokenize_identifier(iss);
        } else { // must be a symbol
          tokenized = tokenize_symbol(iss);
          if (!tokenized) {
            m_tokens.clear();
          }
        }
        trim_ws(iss);
      }
    }

    bool tokenize_integer_constant(std::istream& iss) {
      int n;
      iss >> n;
      if (std::isalpha(iss.peek())) {
        return false; // an integer constant must end at a word boundary
      }

      m_tokens.push_back(IntegerConstant{std::to_string(n)});
      return true;
    }

    bool tokenize_identifier(std::istream& iss) {
      char c;
      std::string identifier;
      while (iss.get(c) && is_word(c)) {
        identifier.append(1, c);
      }

      iss.putback(c);

      auto it = keywords.find(identifier);
      if (it != keywords.end()) {
        m_tokens.push_back(it->second);
      } else {
        m_tokens.push_back(Identifier{identifier});
      }

      return true;
    }

    bool tokenize_symbol(std::istream& iss) {
      const static size_t max_symbol_length = 3;
      std::string symbol;
      const auto prev_state = iss.rdstate();

      for (size_t i = 0; i < max_symbol_length && !iss.eof(); ++i) {
        symbol.push_back(iss.peek()); // keeps the longest match

        if (symbols.find(symbol) != symbols.end()) {
          iss.get(); // consume the character
        } else {
          if (symbol.back() == '.') { // The next character could be '.', thus completing '...'
            iss.get();
          } else {
            symbol.pop_back();
            break;
          }
        }
      }

      auto it = symbols.find(symbol);
      if (it != symbols.end()) {
        m_tokens.push_back(it->second);
        return true;
      } else {
        restore_stream(iss, prev_state, std::move(symbol));
        return false;
      }
    }

    static bool is_word(char c) { return std::isalpha(c) || std::isdigit(c) || c == '_'; }
    static void trim_ws(std::istream& iss) { iss >> std::ws; }
    static void restore_stream(std::istream& iss, const std::istream::iostate state, std::string&& characters) {
      iss.setstate(state);
      while (!characters.empty()) { // put back the characters in reverse order of extraction
        iss.putback(characters.back());
        characters.pop_back();
      }
    }

    static inline const std::unordered_map<std::string, Keyword> keywords{
        {"int", Keyword::Int}, {"void", Keyword::Void}, {"return", Keyword::Return}};
    C m_tokens;
};

} // namespace details
} // namespace hakcc

#endif