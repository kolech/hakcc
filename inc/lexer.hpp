#ifndef _HAKCC_LEXER_HPP_
#define _HAKCC_LEXER_HPP_

#include "token.hpp"
#include <cctype>
#include <istream>
#include <sstream>
#include <string>
#include <vector>

namespace hakcc {
namespace details {

class Lexer {
  public:
    template <typename C = std::vector<Token>>
    C tokenize(const std::string& input) {
      C tokens;
      std::istringstream iss{input};
      tokenize(iss, tokens);
      return tokens;
    }

  private:
    template <typename C>
    void tokenize(std::istream& iss, C& tokens) {
      bool tokenized = true;

      trim_ws(iss);
      while (iss && !iss.eof() && tokenized) {
        char c = iss.peek();

        if (std::isdigit(static_cast<unsigned char>(c))) {
          tokenized = tokenize_integer_constant(iss, tokens);
        } else if (is_word(c)) {
          tokenized = tokenize_identifier(iss, tokens);
        } else { // must be a symbol
          tokenized = tokenize_symbol(iss, tokens);
        }
        trim_ws(iss);
      }

      if (!tokenized) {
        tokens.clear();
      }
    }

    template <typename C>
    bool tokenize_integer_constant(std::istream& iss, C& tokens) {
      int n;
      iss >> n;
      if (iss.fail()) {
        return false;
      }
      if (std::isalpha(static_cast<unsigned char>(iss.peek()))) {
        return false; // an integer constant must end at a word boundary
      }

      tokens.push_back(IntegerConstant{std::to_string(n)});
      return true;
    }

    template <typename C>
    bool tokenize_identifier(std::istream& iss, C& tokens) {
      char c;
      std::string identifier;
      while (iss.get(c) && is_word(c)) {
        identifier.append(1, c);
      }

      if (iss) {
        iss.putback(c);
      }

      auto it = keywords.find(identifier);
      if (it != keywords.end()) {
        tokens.push_back(it->second);
      } else {
        tokens.push_back(Identifier{identifier});
      }

      return true;
    }

    template <typename C>
    bool tokenize_symbol(std::istream& iss, C& tokens) {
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
        tokens.push_back(it->second);
        return true;
      } else {
        restore_stream(iss, prev_state, std::move(symbol));
        return false;
      }
    }

    static bool is_word(char c) {
      const unsigned char value = static_cast<unsigned char>(c);
      return std::isalpha(value) || std::isdigit(value) || c == '_';
    }
    static void trim_ws(std::istream& iss) { iss >> std::ws; }
    static void restore_stream(std::istream& iss, const std::istream::iostate state, std::string&& characters) {
      iss.setstate(state);
      while (!characters.empty()) { // put back the characters in reverse order of extraction
        iss.putback(characters.back());
        characters.pop_back();
      }
    }
};

} // namespace details
} // namespace hakcc

#endif