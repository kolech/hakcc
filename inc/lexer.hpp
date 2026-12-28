#ifndef _HAKCC_LEXER_HPP_
#define _HAKCC_LEXER_HPP_

#include "token.hpp"
#include <algorithm>
#include <regex>
#include <string>
#include <vector>

namespace hakcc {
namespace details {

template <typename C = std::vector<Token>>
class Lexer {
  public:
    C tokenize(const std::string& input) {
      C tokens;
      auto tokens_begin = std::sregex_iterator(input.begin(), input.end(), identifierRegex);
      auto tokens_end = std::sregex_iterator{};

      std::transform(tokens_begin, tokens_end, std::back_inserter(tokens), [](const auto& match) { return Identifier{match.str()}; });

      return tokens;
    }

  private:
    inline static const std::regex identifierRegex{R"([a-zA-Z0-9_]+)"};
};

} // namespace details
} // namespace hakcc

#endif