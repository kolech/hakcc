#include "lexer.hpp"
#include <gtest/gtest.h>
#include <ostream>
#include <sstream>
#include <vector>

namespace hakcc {
namespace details {

using AssertionResult = ::testing::AssertionResult;

void PrintTo(const Identifier& identifier, std::ostream* output) { *output << "Identifier {\"" << identifier.value << "\"}"; }

void PrintTo(const IntegerConstant& integer, std::ostream* output) { *output << "IntegerConstant {\"" << integer.value << "\"}"; }

void PrintTo(Keyword keyword, std::ostream* output) { *output << "Keyword {\"" << toString(keyword) << "\"}"; }

void PrintTo(Symbol symbol, std::ostream* output) { *output << "Symbol {\"" << toString(symbol) << "\"}"; }

std::string DescribeToken(const Token& token) {
  return std::visit(
      [](const auto& value) {
        std::ostringstream output;
        PrintTo(value, &output);
        return output.str();
      },
      token);
}

AssertionResult TokensEqual(const std::vector<Token>& expected, const std::vector<Token>& actual) {
  if (expected == actual) {
    return ::testing::AssertionSuccess();
  }

  AssertionResult result = ::testing::AssertionFailure();
  result << "Expected tokens:";
  for (std::size_t index = 0; index < expected.size(); ++index) {
    result << "\n  " << DescribeToken(expected[index]);
  }
  result << "\nActual tokens:";
  for (std::size_t index = 0; index < actual.size(); ++index) {
    result << "\n  " << DescribeToken(actual[index]);
  }
  return result;
}

TEST(ALexer, TokenizesValidIdentifiers) {
  // Arrange
  const std::string input{"A a _ name_, name_2 "};
  const std::vector<Token> expectedTokens{Identifier{"A"}, Identifier{"a"}, Identifier{"_"}, Identifier{"name_"}, Identifier{"name_2"}};
  Lexer lexer;

  // Act
  const auto tokens = lexer.tokenize(input);

  // Assert
  const auto comparison = TokensEqual(expectedTokens, tokens);
  if (!comparison) {
    ADD_FAILURE() << comparison.message();
  }
}

} // namespace details
} // namespace hakcc