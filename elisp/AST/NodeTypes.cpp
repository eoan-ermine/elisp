#include "elisp/AST/NodeTypes.hpp"

namespace elisp::AST {

Atom::Atom(Token token) noexcept : token(std::move(token)) {}

AtomPtr createAtomP(Token atom) noexcept {
  return std::make_unique<Atom>(std::move(atom));
}

Expr::Expr(AtomPtr atom, std::vector<ExprPtrVariant> exprs) noexcept
    : atom(std::move(atom)), exprs(std::move(exprs)) {}

ExprPtrVariant createExprEPV(AtomPtr atom, std::vector<ExprPtrVariant> exprs) {
  return std::make_unique<Expr>(std::move(atom), std::move(exprs));
}

NullExpr::NullExpr() noexcept {}

ExprPtrVariant createNullEPV() { return std::make_unique<NullExpr>(); }

LiteralExpr::LiteralExpr(int value) noexcept : value(value) {}

LiteralExpr::LiteralExpr(std::string value) noexcept
    : value(std::move(value)) {}

LiteralExprPtr createLiteralEPV(int value) {
  return std::make_unique<LiteralExpr>(value);
}

LiteralExprPtr createLiteralEPV(std::string value) {
  return std::make_unique<LiteralExpr>(std::move(value));
}

} // namespace elisp::AST