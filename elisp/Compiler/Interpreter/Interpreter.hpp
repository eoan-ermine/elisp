#pragma once

#include "elisp/AST/ASTVisitor.hpp"
#include "elisp/AST/NodeTypes.hpp"
#include "elisp/Compiler/CompilerFlags.hpp"
#include "elisp/Compiler/Object.hpp"

#include <map>

namespace elisp::Interpreter {

using namespace AST;

using Types::Token;
using Type = Types::Token::Type;

class Interpreter : public ASTVisitor<Object> {
public:
  explicit Interpreter(elisp::Compiler::CompilerFlags *flags);
  ~Interpreter();

private:
  Object visitAtom(const AST::AtomPtr &atom) override;
  Object visitNullExpr(const AST::NullExprPtr &expr) override;
  Object visitLiteralExpr(const AST::LiteralExprPtr &expr) override;
  Object visitExpr(const AST::ExprPtr &expr) override;

  elisp::Compiler::CompilerFlags *flags;
  std::map<std::string_view, void*> lib_handles;
};

} // namespace elisp::Interpreter