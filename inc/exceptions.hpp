#ifndef HAKCC_EXCEPTIONS_HPP_
#define HAKCC_EXCEPTIONS_HPP_

#include "token.hpp"
#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <string>

namespace hakcc {
namespace details {

class InvalidToken : public std::runtime_error {
  public:
    InvalidToken(std::size_t position, const std::string& message = "")
        : std::runtime_error(extend_message(message)), m_position(position) {}

    std::size_t position() const noexcept { return m_position; }

  private:
    std::string extend_message(const std::string& message) {
      std::ostringstream oss;
      oss << "Invalid token at " << m_position << "': " << message;
      return oss.str();
    }
    std::size_t m_position;
};

class UnexpectedToken : public std::runtime_error {
  public:
    UnexpectedToken(std::size_t position, const Token& expected, const Token& found, const std::string& message = "")
        : std::runtime_error(extend_message(expected, found, message)), m_position(position) {}

    std::size_t position() const noexcept { return m_position; }

  private:
    std::string extend_message(const Token& expected, const Token& found, const std::string& message) {
      std::ostringstream oss;
      oss << "Unexpected token at " << m_position << ". Expected: '" << toString(expected) << "', found: '"
          << toString(found) << "': " << message;
      return oss.str();
    }

    std::size_t m_position;
};

} // namespace details
} // namespace hakcc

#endif
