#ifndef HAKCC_INTEGER_CONSTANT_EXP_HPP_
#define HAKCC_INTEGER_CONSTANT_EXP_HPP_

namespace hakcc {
namespace details {

class IntegerConstantExp {
  public:
    IntegerConstantExp(int value) : m_value(value) {}

  private:
    int m_value;
};

} // namespace details
} // namespace hakcc

#endif