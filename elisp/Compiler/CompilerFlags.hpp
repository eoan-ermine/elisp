#pragma once

#include <string>

namespace elisp::Compiler {

enum class ExecutionMode { PARSE, INTERPRET };

class CompilerFlags {
public:
  CompilerFlags() : executionMode(ExecutionMode::PARSE) {};
  ~CompilerFlags() = default;

  void setExecutionMode(ExecutionMode mode);
  [[nodiscard]] ExecutionMode getExecutionMode() const;

  void setLibsPath(std::string libs_path);
  [[nodiscard]] const std::string &getLibsPath() const;

private:
  ExecutionMode executionMode;
  std::string libsPath;
};

} // namespace elisp::Compiler