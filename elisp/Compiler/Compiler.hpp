#pragma once

#include "elisp/Compiler/CompilerFlags.hpp"

#include <filesystem>

namespace elisp::Compiler {

namespace fs = std::filesystem;

class Compiler {
public:
  explicit Compiler(CompilerFlags *flags) : flags(std::move(flags)) { }
  ~Compiler() = default;

  void run(const fs::path &);

private:
  CompilerFlags *flags;
};

} // namespace elisp::Compiler