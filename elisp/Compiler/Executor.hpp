#pragma once

#include "elisp/AST/NodeTypes.hpp"
#include "elisp/Compiler/CompilerFlags.hpp"
#include "elisp/Compiler/Object.hpp"

namespace elisp::Compiler {

class Executor {
public:
  template <typename T> static std::unique_ptr<Executor> Create(CompilerFlags *flags) {
    return std::make_unique<Executor>(std::make_unique<holder<T>>(flags));
  }

  template <typename T>
  explicit Executor(std::unique_ptr<T> ptr) : ptr(std::move(ptr)) {}

  Object visit(const AST::ExprPtrVariant &expr) { return ptr->visit(expr); }

private:
  struct base_holder {
    virtual ~base_holder() {}
    virtual Object visit(const AST::ExprPtrVariant &expr) = 0;
  };

  template <typename T> struct holder : base_holder {
    T executor;

    holder(CompilerFlags *flags) : executor(flags) {}

    Object visit(const AST::ExprPtrVariant &expr) override {
      return executor.visit(expr);
    }
  };

  std::unique_ptr<base_holder> ptr;
};

} // namespace elisp::Compiler