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

inline const std::unordered_map<std::string, Keyword> keywords{{"_Alignas", Keyword::Alignas},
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

} // namespace details
} // namespace hakcc

#endif // HAKCC_KEYWORD_HPP_
