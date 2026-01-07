#pragma once

#include <string>
#include <variant>

namespace elisp {

using Object = std::variant<int, std::string>;

}