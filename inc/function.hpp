#ifndef HAKCC_FUNCTION_HPP_
#define HAKCC_FUNCTION_HPP_

#include "statement.hpp"
#include <string>

namespace hakcc {
namespace details {

class Function {
  public:
    Function(const std::string& name, Statement body) : m_name(name), m_body(body) {}

  private:
    std::string m_name;
    Statement m_body;
};

} // namespace details
} // namespace hakcc

#endif