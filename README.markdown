Silly lisp interpreter that defines NO FUNCTIONS, so user must do it.

Sample definition (with some dumb error handling) of '+' function:

```cpp
// plus.cpp
#include <variant>
#include <vector>

#include "elisp/AST/NodeTypes.hpp"

extern "C" {

std::variant<int, std::string> extractIntValue(
    const elisp::AST::ExprPtrVariant& expr,
    std::variant<int, std::string> (*evaluateCb)(
        const elisp::AST::ExprPtrVariant&, void*
    ),
    void* interpreter
) {
    auto *literal_ptr = std::get_if<elisp::AST::LiteralExprPtr>(&expr);
    if (literal_ptr) {
        auto& literal_value = (*literal_ptr)->value;
        if (auto int_val = std::get_if<int>(&literal_value)) {
            return *int_val;
        } else {
            return std::string("Error: plus expects integer arguments, got string");
        }
    } else {
        auto result = evaluateCb(expr, interpreter);
        if (auto int_result = std::get_if<int>(&result)) {
            return *int_result;
        } else {
	    return std::string("Error: plus expects integer arguments, got string");
        }
    }
}

std::variant<int, std::string> f(
    const std::vector<elisp::AST::ExprPtrVariant>& args,
    std::variant<int, std::string> (*evaluateCb)(
        const elisp::AST::ExprPtrVariant&, void*
    ),
    void* interpreter
) {
    if (args.size() < 2) {
        return std::string("Error: plus requires at least 2 arguments");
    }

    auto lhs_result = extractIntValue(args[0], evaluateCb, interpreter);
    if (auto error_str = std::get_if<std::string>(&lhs_result)) {
        return *error_str;
    }
    int lhs = std::get<int>(lhs_result);

    auto rhs_result = extractIntValue(args[1], evaluateCb, interpreter);
    if (auto error_str = std::get_if<std::string>(&rhs_result)) {
        return *error_str;
    }
    int rhs = std::get<int>(rhs_result);

    return lhs + rhs;
}

}
```

```bash
clang++ --std=c++23 plus.cpp -shared -fPIC -o +.so
```

Sample elisp code:

```lisp
(+ 2 (+ 3 2))
```

```bash
eoanermine@eoanermine:~/$ elisp --libs_path PATH_TO_DIR_WITH_PLUS_SO test.expr 
7
```