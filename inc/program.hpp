#ifndef HAKCC_PROGRAM_HPP_
#define HAKCC_PROGRAM_HPP_

#include "function.hpp"
#include <utility>

namespace hakcc {
namespace details {

class Program {
  public:
    Program(Function function) : m_function(std::move(function)) {}

  private:
    Function m_function;
};

} // namespace details
} // namespace hakcc

#endif