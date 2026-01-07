#include "elisp/Compiler/CompilerFlags.hpp"

namespace elisp::Compiler {

void CompilerFlags::setExecutionMode(ExecutionMode mode) {
  executionMode = mode;
}

ExecutionMode CompilerFlags::getExecutionMode() const { return executionMode; }

void CompilerFlags::setLibsPath(std::string libs_path) {
  libsPath = std::move(libs_path);
}

[[nodiscard]] const std::string& CompilerFlags::getLibsPath() const {
  return libsPath;
}

} // namespace elisp::Compiler