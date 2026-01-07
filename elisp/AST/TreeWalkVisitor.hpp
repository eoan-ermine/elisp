#pragma once

#include "elisp/AST/ASTVisitor.hpp"

namespace elisp::AST {

class TreeWalkVisitor : public elisp::AST::ASTVisitor<> {
public:
  virtual void visitAtom(const AtomPtr &atom) override {}

  virtual void visitNullExpr(const NullExprPtr &expr) override {}

  virtual void visitLiteralExpr(const LiteralExprPtr &expr) override {}

  virtual void visitExpr(const ExprPtr &expr) override {
    visitAtom(expr->atom);
    for (const auto &expr : expr->exprs) {
      visit(expr);
    }
  }
};

} // namespace elisp::AST
