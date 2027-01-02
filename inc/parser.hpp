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

  private:
    It m_first;
    It m_last;
    std::size_t m_position{0};
};

template <input_iterator_of<Token> It>
static inline Program parse(It first, It last) {
  Parser parser{first, last};
  return parser.parse();
}

} // namespace details
} // namespace hakcc
#endif // _HAKCC_PARSER_HPP_