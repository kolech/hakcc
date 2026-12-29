#include "lexer.hpp"
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <ostream>
#include <sstream>
#include <vector>

namespace hakcc {
namespace details {

using AssertionResult = ::testing::AssertionResult;

namespace {
void PrintTo(const Identifier& identifier, std::ostream* output) {
  *output << "Identifier {\"" << identifier.value << "\"}";
}
void PrintTo(const IntegerConstant& integer, std::ostream* output) {
  *output << "IntegerConstant {\"" << integer.value << "\"}";
}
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
} // namespace

TEST(ALexer, TokenizesValidIdentifiers) {
  // Arrange
  Lexer lexer;
  const std::vector<std::string> inputs{"A", "a", "_", "name_", "name_2"};
  const std::vector<Token> expectedTokens{Identifier{"A"}, Identifier{"a"}, Identifier{"_"}, Identifier{"name_"},
                                          Identifier{"name_2"}};

  for (size_t i = 0; i < inputs.size(); ++i) {
    // Act
    const auto tokens = lexer.tokenize(inputs[i]);

    // Assert
    ASSERT_THAT(tokens.size(), 1U) << "Failed to tokenize input: " << inputs[i];
    EXPECT_TOKEN_EQ(tokens[0], expectedTokens[i]);
  }
}

TEST(ALexer, VerifiesAnIdentifierDoesNotStartWithANumber) {
  // Arrange
  const std::string input{"1name"};
  Lexer lexer;

  // Act
  const auto tokens = lexer.tokenize(input);

  // Assert
  EXPECT_TRUE(tokens.empty());
}

TEST(ALexer, TokenizesKeywords) {
  // Arrange
  Lexer lexer;
  const std::vector<std::string> inputs{"int", "void", "return"};
  const std::vector<Token> expectedTokens{Keyword::Int, Keyword::Void, Keyword::Return};

  for (size_t i = 0; i < inputs.size(); ++i) {
    // Act
    const auto tokens = lexer.tokenize(inputs[i]);

    // Assert
    ASSERT_THAT(tokens.size(), 1U) << "Failed to tokenize input: " << inputs[i];
    EXPECT_TOKEN_EQ(tokens[0], expectedTokens[i]);
  }
}

TEST(ALexer, TokenizesSymbols) {
  // Arrange
  Lexer lexer;
  const std::vector<std::string> inputs{"(", ")", "{", "}", ";"};
  const std::vector<Token> expectedTokens{Symbol::LeftParen, Symbol::RightParen, Symbol::LeftBrace, Symbol::RightBrace,
                                          Symbol::Semicolon};

  for (size_t i = 0; i < inputs.size(); ++i) {
    // Act
    const auto tokens = lexer.tokenize(inputs[i]);

    // Assert
    ASSERT_THAT(tokens.size(), 1U) << "Failed to tokenize input: " << inputs[i];
    EXPECT_TOKEN_EQ(tokens[0], expectedTokens[i]);
  }
}

TEST(ALexer, HandlesInvalidSymbols) {
  // Arrange
  const std::string input{"@"};
  Lexer lexer;

  // Act
  const auto tokens = lexer.tokenize(input);

  // Assert
  EXPECT_TRUE(tokens.empty());
}

TEST(ALexer, TokenizesMultipleTokens) {
  // Arrange
  const std::string input{"int main() { return 0; }"};
  const std::vector<Token> expectedTokens{Keyword::Int,         Identifier{"main"}, Symbol::LeftParen,
                                          Symbol::RightParen,   Symbol::LeftBrace,  Keyword::Return,
                                          IntegerConstant{"0"}, Symbol::Semicolon,  Symbol::RightBrace};
  Lexer lexer;

  // Act
  const auto tokens = lexer.tokenize(input);

  // Assert
  const auto match = TokensEqual(expectedTokens, tokens);
  if (!match) {
    ADD_FAILURE() << match.message();
  }
}

} // namespace details
} // namespace hakcc