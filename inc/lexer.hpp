#ifndef _HAKCC_LEXER_HPP_
#define _HAKCC_LEXER_HPP_

#include "token.hpp"
#include <string>
#include <vector>

namespace hakcc {
namespace details {

template <typename C = std::vector<Token>> class Lexer {
public:
  C tokenize(const std::string &) { return C{}; }
};

} // namespace details
} // namespace hakcc

#endif