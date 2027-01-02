#ifndef HAKCC_STATEMENT_HPP_
#define HAKCC_STATEMENT_HPP_

#include "return_statement.hpp"
#include <variant>

namespace hakcc {
namespace details {

using Statement = std::variant<ReturnStatement>;

} // namespace details
} // namespace hakcc

#endif