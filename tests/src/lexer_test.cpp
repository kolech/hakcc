#include "lexer.hpp"
#include <cctype>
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

class LexerTestHelper {
  protected:
    std::vector<Token> tokenize(const std::string& input) {
      std::vector<Token> tokens;
      Tokenizer tokenizer{input.begin(), input.end(), std::back_inserter(tokens)};
      if (!tokenizer.tokenize()) {
        tokens.clear();
      }
      return tokens;
    }
};

class ALexer : public ::testing::Test, public LexerTestHelper {};

TEST_F(ALexer, TokenizesValidIdentifiers) {
  // Arrange
  const std::vector<std::string> inputs{"A", "a", "_", "name_", "name_2"};
  const std::vector<Token> expectedTokens{Identifier{"A"}, Identifier{"a"}, Identifier{"_"}, Identifier{"name_"},
                                          Identifier{"name_2"}};

  for (size_t i = 0; i < inputs.size(); ++i) {
    // Act
    const auto tokens = tokenize(inputs[i]);

    // Assert
    ASSERT_THAT(tokens.size(), 1U) << "Failed to tokenize input: " << inputs[i];
    EXPECT_TOKEN_EQ(expectedTokens[i], tokens[0]);
  }
}

TEST_F(ALexer, VerifiesAnIdentifierDoesNotStartWithANumber) {
  // Arrange
  const std::string input{"1name"};

  // Act
  const auto tokens = tokenize(input);

  // Assert
  EXPECT_TRUE(tokens.empty());
}

TEST_F(ALexer, HandlesEmptyInput) {
  // Arrange
  const std::string input{"    "};

  // Act
  const auto tokens = tokenize(input);

  // Assert
  EXPECT_TRUE(tokens.empty());
}

/*================ BEGIN: Test cases for valid symbols and keywords ================*/
using TestParam = std::pair<std::string, Token>;
class LexerTest : public ::testing::TestWithParam<TestParam>, public LexerTestHelper {};

TEST_P(LexerTest, Tokenizes) {
  const auto& [symbolString, symbol] = GetParam();

  const auto tokens = tokenize(symbolString);

  EXPECT_THAT(tokens.size(), 1U) << "Failed to tokenize input: " << symbolString;
  EXPECT_TOKEN_EQ(symbol, tokens[0]);
}

template <typename FixedTokens>
std::vector<TestParam> Cases(const FixedTokens& fixedTokens) {
  std::vector<TestParam> cases;
  cases.reserve(fixedTokens.size());
  for (const auto& [spelling, symbol] : fixedTokens) {
    cases.emplace_back(spelling, symbol);
  }
  return cases;
}

INSTANTIATE_TEST_SUITE_P(C17Symbols, LexerTest, ::testing::ValuesIn(Cases(symbols)),
                         [](const ::testing::TestParamInfo<LexerTest::ParamType>& info) {
                           return std::to_string(info.index);
                         });

INSTANTIATE_TEST_SUITE_P(C17Keywords, LexerTest, ::testing::ValuesIn(Cases(keywords)),
                         [](const ::testing::TestParamInfo<LexerTest::ParamType>& info) {
                           return std::to_string(info.index);
                         });
/*================ END: Test cases for valid symbols and keywords ================*/

TEST_F(ALexer, HandlesInvalidSymbols) {
  // Arrange
  const std::string input{"@"};

  // Act
  const auto tokens = tokenize(input);

  // Assert
  EXPECT_TRUE(tokens.empty());
}

TEST_F(ALexer, TokenizesMultipleTokens) {
  // Arrange
  const std::string input{"int main() { return 0; }"};
  const std::vector<Token> expectedTokens{Keyword::Int,         Identifier{"main"}, Symbol::LeftParen,
                                          Symbol::RightParen,   Symbol::LeftBrace,  Keyword::Return,
                                          IntegerConstant{"0"}, Symbol::Semicolon,  Symbol::RightBrace};

  // Act
  const auto tokens = tokenize(input);

  // Assert
  const auto match = TokensEqual(expectedTokens, tokens);
  if (!match) {
    ADD_FAILURE() << match.message();
  }
}

} // namespace details
} // namespace hakcc