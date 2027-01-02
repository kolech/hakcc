#ifndef HAKCC_EXPRESSION_HPP_
#define HAKCC_EXPRESSION_HPP_

#include "integer_constant_exp.hpp"
#include <variant>

namespace hakcc {
namespace details {

using Expression = std::variant<IntegerConstantExp>;

} // namespace details
} // namespace hakcc

#endif