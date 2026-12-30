#ifndef _HAKCC_TOKEN_HPP_
#define _HAKCC_TOKEN_HPP_

#include "keyword.hpp"
#include "symbol.hpp"
#include <string>
#include <variant>

namespace hakcc {
namespace details {

struct Identifier {
    std::string value;

    friend bool operator==(const Identifier& lhs, const Identifier& rhs) { return lhs.value == rhs.value; }
    friend bool operator!=(const Identifier& lhs, const Identifier& rhs) { return !(lhs == rhs); }
};

struct IntegerConstant {
    std::string value;

    friend bool operator==(const IntegerConstant& lhs, const IntegerConstant& rhs) { return lhs.value == rhs.value; }
    friend bool operator!=(const IntegerConstant& lhs, const IntegerConstant& rhs) { return !(lhs == rhs); }
};

using Token = std::variant<Identifier, IntegerConstant, Keyword, Symbol>;

} // namespace details
} // namespace hakcc

#endif