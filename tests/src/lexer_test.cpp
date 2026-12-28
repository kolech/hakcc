#include "lexer.hpp"
#include <gtest/gtest.h>
#include <type_traits>

namespace hakcc {
namespace details {

std::string DescribeToken(const Token& token) {
  return std::visit(
      [](const auto& value) -> std::string {
        using T = std::decay_t<decltype(value)>;
        if constexpr (std::is_same_v<T, Identifier>) {
          return "Identifier \"" + value.value + "\"";
        } else if constexpr (std::is_same_v<T, IntegerConstant>) {
          return "IntegerConstant \"" + value.value + "\"";
        } else if constexpr (std::is_same_v<T, Keyword>) {
          return "Keyword \"" + std::string{toString(value)} + "\"";
        } else if constexpr (std::is_same_v<T, Symbol>) {
          return "Symbol \"" + std::string{toString(value)} + "\"";
        }
        return "unknown";
      },
      token);
}

// clang-format off
#define EXPECT_TOKEN_EQ(expected, actual)                                      \
  {                                                                            \
    const auto &expected_token = (expected);                                   \
    const auto &actual_token = (actual);                                       \
    if (actual_token != expected_token) {                                      \
      ADD_FAILURE() << "Expected: " << DescribeToken(expected_token)           \
                    << "\nActual: " << DescribeToken(actual_token);            \
    }                                                                          \
  }
// clang-format on

TEST(ALexer, TokenizesValidIdentifiers) {
  // Arrange
  const std::vector<std::string> identifiers{"A", "a", "_"};
  std::string input;
  for (const auto& identifier : identifiers) {
    input += identifier;
  }
  Lexer lexer;

  // Act
  const auto tokens = lexer.tokenize(input);

  // Assert
  ASSERT_EQ(tokens.size(), identifiers.size());
  for (size_t i = 0; i < identifiers.size(); ++i) {
    EXPECT_TOKEN_EQ(Token{Identifier{identifiers[i]}}, tokens[i]);
  }
}

} // namespace details
} // namespace hakcc