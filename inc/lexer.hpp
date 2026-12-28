#ifndef _HAKCC_LEXER_HPP_
#define _HAKCC_LEXER_HPP_

#include "token.hpp"
#include <algorithm>
#include <regex>
#include <string>
#include <unordered_map>
#include <vector>

namespace hakcc {
namespace details {

template <typename C = std::vector<Token>>
class Lexer {
  public:
    C tokenize(const std::string& input) {
      C tokens;
      auto tokens_begin = std::sregex_iterator(input.begin(), input.end(), tokenRegex);
      auto tokens_end = std::sregex_iterator{};

      for (auto match_it = tokens_begin; match_it != tokens_end; ++match_it) {
        const auto& match = match_it->str();
        auto it = keywords.find(match);
        if (it != keywords.end()) {
          tokens.push_back(it->second);
        } else {
          auto symbol_it = symbols.find(match);
          if (symbol_it != symbols.end()) {
            tokens.push_back(symbol_it->second);
          } else {
            tokens.push_back(Identifier{match});
          }
        }
      }

      return tokens;
    }

  private:
    static inline const std::regex tokenRegex{R"(^[a-zA-Z_][a-zA-Z0-9_]*|[\(\)\{\};]$)"};

    // clang-format off
    static inline const std::unordered_map<std::string, Keyword> keywords {{"int", Keyword::Int},
                                                                           {"void", Keyword::Void},
                                                                           {"return", Keyword::Return}};
    static inline const std::unordered_map<std::string, Symbol> symbols {{"(", Symbol::LeftParen},
                                                                         {")", Symbol::RightParen},
                                                                         {"{", Symbol::LeftBrace},
                                                                         {"}", Symbol::RightBrace},
                                                                         {";", Symbol::Semicolon}};
    // clang-format on
};

} // namespace details
} // namespace hakcc

#endif