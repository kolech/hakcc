#ifndef HAKCC_KEYWORD_HPP_
#define HAKCC_KEYWORD_HPP_

#include <string>
#include <unordered_map>

namespace hakcc {
namespace details {

enum class Keyword {
  Alignas,
  Alignof,
  Auto,
  Bool,
  Break,
  Case,
  Char,
  Complex,
  Const,
  Continue,
  Default,
  Do,
  Double,
  Else,
  Enum,
  Extern,
  Float,
  For,
  Generic,
  Goto,
  If,
  Imaginary,
  Inline,
  Int,
  Long,
  Noreturn,
  Register,
  Restrict,
  Return,
  Short,
  Signed,
  Sizeof,
  Static,
  StaticAssert,
  Struct,
  Switch,
  ThreadLocal,
  Typedef,
  Union,
  Unsigned,
  Void,
  Volatile,
  While,
};

inline const char* toString(Keyword keyword) {
  switch (keyword) {
  case Keyword::Alignas:
    return "_Alignas";
  case Keyword::Alignof:
    return "_Alignof";
  case Keyword::Auto:
    return "auto";
  case Keyword::Bool:
    return "_Bool";
  case Keyword::Break:
    return "break";
  case Keyword::Case:
    return "case";
  case Keyword::Char:
    return "char";
  case Keyword::Complex:
    return "_Complex";
  case Keyword::Const:
    return "const";
  case Keyword::Continue:
    return "continue";
  case Keyword::Default:
    return "default";
  case Keyword::Do:
    return "do";
  case Keyword::Double:
    return "double";
  case Keyword::Else:
    return "else";
  case Keyword::Enum:
    return "enum";
  case Keyword::Extern:
    return "extern";
  case Keyword::Float:
    return "float";
  case Keyword::For:
    return "for";
  case Keyword::Generic:
    return "_Generic";
  case Keyword::Goto:
    return "goto";
  case Keyword::If:
    return "if";
  case Keyword::Imaginary:
    return "_Imaginary";
  case Keyword::Inline:
    return "inline";
  case Keyword::Int:
    return "int";
  case Keyword::Long:
    return "long";
  case Keyword::Noreturn:
    return "_Noreturn";
  case Keyword::Register:
    return "register";
  case Keyword::Restrict:
    return "restrict";
  case Keyword::Return:
    return "return";
  case Keyword::Short:
    return "short";
  case Keyword::Signed:
    return "signed";
  case Keyword::Sizeof:
    return "sizeof";
  case Keyword::Static:
    return "static";
  case Keyword::StaticAssert:
    return "_Static_assert";
  case Keyword::Struct:
    return "struct";
  case Keyword::Switch:
    return "switch";
  case Keyword::ThreadLocal:
    return "_Thread_local";
  case Keyword::Typedef:
    return "typedef";
  case Keyword::Union:
    return "union";
  case Keyword::Unsigned:
    return "unsigned";
  case Keyword::Void:
    return "void";
  case Keyword::Volatile:
    return "volatile";
  case Keyword::While:
    return "while";
  default:
    return "unknown";
  }
}

} // namespace details
} // namespace hakcc

#endif // HAKCC_KEYWORD_HPP_
