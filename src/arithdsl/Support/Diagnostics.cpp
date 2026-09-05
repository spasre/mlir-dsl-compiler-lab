#include "arithdsl/Support/Diagnostics.h"

#include <stdexcept>

namespace arithdsl {

[[noreturn]] void reportDiagnostic(const char *message) {
  throw std::runtime_error(message);
}

[[noreturn]] void reportDiagnostic(const std::string &message) {
  throw std::runtime_error(message);
}

[[noreturn]] void reportDiagnostic(const SourceLocation &loc, const std::string &message) {
  throw std::runtime_error(
      message + " at line " + std::to_string(loc.line) + ", column " + std::to_string(loc.column));
}

} // namespace arithdsl
