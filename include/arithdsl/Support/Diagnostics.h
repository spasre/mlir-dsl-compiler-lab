#pragma once

#include "arithdsl/AST/AST.h"

#include <string>

namespace arithdsl {

[[noreturn]] void reportDiagnostic(const char *message);
[[noreturn]] void reportDiagnostic(const std::string &message);
[[noreturn]] void reportDiagnostic(const SourceLocation &loc, const std::string &message);
}
