#ifndef _HAKCC_BUILTIN_TOKENS_HPP_
#define _HAKCC_BUILTIN_TOKENS_HPP_

#include "token.hpp"
#include <optional>
#include <string>

namespace hakcc {
namespace details {

class BuiltInTokens {
    using Container = std::unordered_map<std::string, Token>;

  public:
    static std::optional<Token> get(const std::string& raw_token) {
      auto it = tokens.find(raw_token);
      if (it != tokens.end()) {
        return it->second;
      }

      return {};
    }

    Container::const_iterator begin() { return tokens.begin(); }
    Container::const_iterator end() { return tokens.end(); }

  private:
    static inline const Container tokens{{"[", Symbol::LeftBracket},
                                         {"<:", Symbol::LeftBracket},
                                         {"]", Symbol::RightBracket},
                                         {":>", Symbol::RightBracket},
                                         {"(", Symbol::LeftParen},
                                         {")", Symbol::RightParen},
                                         {"{", Symbol::LeftBrace},
                                         {"<%", Symbol::LeftBrace},
                                         {"}", Symbol::RightBrace},
                                         {"%>", Symbol::RightBrace},
                                         {".", Symbol::Dot},
                                         {"->", Symbol::Arrow},
                                         {"++", Symbol::Increment},
                                         {"--", Symbol::Decrement},
                                         {"&", Symbol::Ampersand},
                                         {"*", Symbol::Asterisk},
                                         {"+", Symbol::Plus},
                                         {"-", Symbol::Minus},
                                         {"~", Symbol::Tilde},
                                         {"!", Symbol::Exclamation},
                                         {"/", Symbol::Slash},
                                         {"%", Symbol::Percent},
                                         {"<<", Symbol::LeftShift},
                                         {">>", Symbol::RightShift},
                                         {"<", Symbol::LessThan},
                                         {">", Symbol::GreaterThan},
                                         {"<=", Symbol::LessEqual},
                                         {">=", Symbol::GreaterEqual},
                                         {"==", Symbol::Equal},
                                         {"!=", Symbol::NotEqual},
                                         {"^", Symbol::Caret},
                                         {"|", Symbol::Pipe},
                                         {"&&", Symbol::LogicalAnd},
                                         {"||", Symbol::LogicalOr},
                                         {"?", Symbol::Question},
                                         {":", Symbol::Colon},
                                         {";", Symbol::Semicolon},
                                         {"...", Symbol::Ellipsis},
                                         {"=", Symbol::Assign},
                                         {"*=", Symbol::MultiplyAssign},
                                         {"/=", Symbol::DivideAssign},
                                         {"%=", Symbol::ModuloAssign},
                                         {"+=", Symbol::AddAssign},
                                         {"-=", Symbol::SubtractAssign},
                                         {"<<=", Symbol::LeftShiftAssign},
                                         {">>=", Symbol::RightShiftAssign},
                                         {"&=", Symbol::AndAssign},
                                         {"^=", Symbol::XorAssign},
                                         {"|=", Symbol::OrAssign},
                                         {",", Symbol::Comma},
                                         {"_Alignas", Keyword::Alignas},
                                         {"_Alignof", Keyword::Alignof},
                                         {"auto", Keyword::Auto},
                                         {"_Bool", Keyword::Bool},
                                         {"break", Keyword::Break},
                                         {"case", Keyword::Case},
                                         {"char", Keyword::Char},
                                         {"_Complex", Keyword::Complex},
                                         {"const", Keyword::Const},
                                         {"continue", Keyword::Continue},
                                         {"default", Keyword::Default},
                                         {"do", Keyword::Do},
                                         {"double", Keyword::Double},
                                         {"else", Keyword::Else},
                                         {"enum", Keyword::Enum},
                                         {"extern", Keyword::Extern},
                                         {"float", Keyword::Float},
                                         {"for", Keyword::For},
                                         {"_Generic", Keyword::Generic},
                                         {"goto", Keyword::Goto},
                                         {"if", Keyword::If},
                                         {"_Imaginary", Keyword::Imaginary},
                                         {"inline", Keyword::Inline},
                                         {"int", Keyword::Int},
                                         {"long", Keyword::Long},
                                         {"_Noreturn", Keyword::Noreturn},
                                         {"register", Keyword::Register},
                                         {"restrict", Keyword::Restrict},
                                         {"return", Keyword::Return},
                                         {"short", Keyword::Short},
                                         {"signed", Keyword::Signed},
                                         {"sizeof", Keyword::Sizeof},
                                         {"static", Keyword::Static},
                                         {"_Static_assert", Keyword::StaticAssert},
                                         {"struct", Keyword::Struct},
                                         {"switch", Keyword::Switch},
                                         {"_Thread_local", Keyword::ThreadLocal},
                                         {"typedef", Keyword::Typedef},
                                         {"union", Keyword::Union},
                                         {"unsigned", Keyword::Unsigned},
                                         {"void", Keyword::Void},
                                         {"volatile", Keyword::Volatile},
                                         {"while", Keyword::While}};
};

} // namespace details
} // namespace hakcc
#endif // _HAKCC_BUILTIN_TOKENS_HPP_