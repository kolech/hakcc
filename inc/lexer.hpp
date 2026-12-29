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
        } else if (is_symbol(c)) {
          tokenized = tokenize_symbol(iss);
        } else if (is_word(c)) {
          tokenized = tokenize_identifier(iss);
        } else { // unexpected char
          m_tokens.clear();
          tokenized = false;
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
      char c;
      iss >> c;
      m_tokens.push_back(symbols.at(c));
      return true; // since the driver already checks if the char is a symbol, this should always succeed.
    }

    static bool is_symbol(char c) { return symbols.count(c); }
    static bool is_word(char c) { return std::isalpha(c) || std::isdigit(c) || c == '_'; }
    static void trim_ws(std::istream& iss) { iss >> std::ws; }

    // clang-format off
    static inline const std::unordered_map<std::string, Keyword> keywords {{"int", Keyword::Int},
                                                                           {"void", Keyword::Void},
                                                                           {"return", Keyword::Return}};
    static inline const std::unordered_map<char, Symbol> symbols {{'(', Symbol::LeftParen},
                                                                  {')', Symbol::RightParen},
                                                                  {'{', Symbol::LeftBrace},
                                                                  {'}', Symbol::RightBrace},
                                                                  {';', Symbol::Semicolon}};
    // clang-format on
    C m_tokens;
};

} // namespace details
} // namespace hakcc

#endif