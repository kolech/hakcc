#include "token.hpp"
#include <gtest/gtest.h>

namespace hakcc {
namespace details {

TEST(Identifier, ComparesValues) {
  EXPECT_EQ(Identifier{"name"}, Identifier{"name"});
  EXPECT_NE(Identifier{"name"}, Identifier{"other"});
}

TEST(IntegerConstant, ComparesValues) {
  EXPECT_EQ(IntegerConstant{"42"}, IntegerConstant{"42"});
  EXPECT_NE(IntegerConstant{"42"}, IntegerConstant{"7"});
}

TEST(Keyword, ConvertsToString) {
  EXPECT_STREQ("int", toString(Keyword::Int));
  EXPECT_STREQ("unknown", toString(static_cast<Keyword>(-1)));
}

TEST(Symbol, ConvertsToString) {
  EXPECT_STREQ("(", toString(Symbol::LeftParen));
  EXPECT_STREQ("unknown", toString(static_cast<Symbol>(-1)));
}

TEST(Token, ComparesAlternativesAndValues) {
  const Token identifier{Identifier{"name"}};
  const Token sameIdentifier{Identifier{"name"}};
  const Token otherIdentifier{Identifier{"other"}};
  const Token integer{IntegerConstant{"name"}};

  EXPECT_EQ(identifier, sameIdentifier);
  EXPECT_NE(identifier, otherIdentifier);
  EXPECT_NE(identifier, integer);
}

} // namespace details
} // namespace hakcc
