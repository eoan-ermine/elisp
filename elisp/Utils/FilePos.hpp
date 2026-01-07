#pragma once

#include <string_view>

namespace elisp::Utils {

struct FilePos {
  std::string_view filename;
  int line;
  int col;

  static FilePos UNKNOWN() { return FilePos{"", -1, -1}; }

  static FilePos UNKNOWN(std::string_view filename) {
    return FilePos{filename, -1, -1};
  }
};

} // namespace elisp::Utils
