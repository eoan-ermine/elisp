#pragma once

namespace elisp::Utils {

template <class... Ts> struct select : Ts... {
  using Ts::operator()...;
};

} // namespace elisp::Utils