#ifndef HAKCC_RETURN_STATEMENT_HPP_
#define HAKCC_RETURN_STATEMENT_HPP_

#include "expression.hpp"
#include <utility>

namespace hakcc {
namespace details {

class ReturnStatement {
  public:
    ReturnStatement(Expression exp) : m_exp(std::move(exp)) {}

  private:
    Expression m_exp;
};

} // namespace details
} // namespace hakcc

#endif