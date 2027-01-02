#ifndef HAKCC_EXCEPTIONS_HPP_
#define HAKCC_EXCEPTIONS_HPP_

#include <cstddef>
#include <stdexcept>
#include <string>

namespace hakcc {
namespace details {

class InvalidToken : public std::runtime_error {
  public:
    InvalidToken(std::size_t position, const std::string& message)
        : std::runtime_error(message), m_position(position) {}

    std::size_t position() const noexcept { return m_position; }

  private:
    std::size_t m_position;
};

} // namespace details
} // namespace hakcc

#endif
