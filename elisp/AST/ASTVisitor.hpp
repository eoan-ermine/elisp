#pragma once

#include "elisp/AST/NodeTypes.hpp"
#include "elisp/Utils/Select.hpp"

namespace elisp::AST {

template <typename Res = void> class ASTVisitor {
public:
  constexpr Res visit(const ExprPtrVariant &expr) {
    return std::visit<Res>(
        Utils::select{
            [&](const ExprPtr &expr) { return visitExpr(expr); },
            [&](const NullExprPtr &expr) { return visitNullExpr(expr); },
            [&](const LiteralExprPtr &expr) { return visitLiteralExpr(expr); }},
        expr);
  }

protected:
  virtual Res visitAtom(const AtomPtr &atom) = 0;
  virtual Res visitNullExpr(const NullExprPtr &expr) = 0;
  virtual Res visitLiteralExpr(const LiteralExprPtr &expr) = 0;
  virtual Res visitExpr(const ExprPtr &expr) = 0;
};

} // namespace elisp::AST