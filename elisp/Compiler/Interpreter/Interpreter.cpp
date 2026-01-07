#include "elisp/Compiler/Interpreter/Interpreter.hpp"
#include "elisp/AST/NodeTypes.hpp"
#include "elisp/Compiler/Interpreter/NamesCollector.hpp"

#include <dlfcn.h>
#include <stdexcept>
#include <stdlib.h>

namespace elisp::Interpreter {

Interpreter::Interpreter(elisp::Compiler::CompilerFlags *flags)
    : flags(std::move(flags)) {}

Object Interpreter::visitAtom(const AST::AtomPtr &atom) {
  return atom->token.toString();
}

Object Interpreter::visitNullExpr(const AST::NullExprPtr &expr) {
  return "null";
}

Object Interpreter::visitLiteralExpr(const AST::LiteralExprPtr &expr) {
  return expr->value;
}

Object evaluate(const AST::ExprPtrVariant &expr, void *interpreter) {
  return static_cast<Interpreter *>(interpreter)->visit(expr);
}

Object evaluateExpression(const std::map<std::string_view, void *> &lib_handles,
                          const AST::ExprPtr &expr, Interpreter *interpreter) {
  using Arg1 = const std::vector<ExprPtrVariant> &;
  using Arg2 = Object (*)(const AST::ExprPtrVariant &, void *);
  auto f = (Object (*)(Arg1, Arg2, void *))dlsym(
      lib_handles.at(expr->atom->token.getLexeme()), "f");

  auto result = f(expr->exprs, &evaluate, (void *)interpreter);

  return std::move(result);
}

Object Interpreter::visitExpr(const AST::ExprPtr &expr) {
  NamesCollector names_collector;
  names_collector.visitExpr(expr);

  for (const auto &lib : names_collector.getLibNames()) {
    std::string lib_name = flags->getLibsPath();
    lib_name += "/";
    lib_name += lib;
    lib_name += ".so";

    auto dl = dlopen(lib_name.c_str(), RTLD_NOW | RTLD_GLOBAL);
    if (!dl) {
      throw std::runtime_error{std::string{"Can't open dl "} + lib_name};
    }

    lib_handles[lib] = std::move(dl);
  }

  return evaluateExpression(lib_handles, expr, this);
}

Interpreter::~Interpreter() {
  for (const auto &[_, handle] : lib_handles) {
    dlclose(handle);
  }
}

} // namespace elisp::Interpreter