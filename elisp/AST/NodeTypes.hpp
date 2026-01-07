#pragma once

#include "elisp/Parser/Token.hpp"

#include <memory>
#include <variant>
#include <vector>

namespace elisp::AST {

struct Atom;
using AtomPtr = std::unique_ptr<Atom>;

struct NullExpr;
using NullExprPtr = std::unique_ptr<NullExpr>;

struct LiteralExpr;
using LiteralExprPtr = std::unique_ptr<LiteralExpr>;

struct Expr;
using ExprPtr = std::unique_ptr<Expr>;

using ExprPtrVariant = std::variant<ExprPtr, NullExprPtr, LiteralExprPtr>;

using elisp::Types::Token;

struct Atom final {
  Token token;
  explicit Atom(Token token) noexcept;
};
AtomPtr createAtomP(Token atom) noexcept;

struct NullExpr final {
  explicit NullExpr() noexcept;
};
ExprPtrVariant createNullEPV();

struct LiteralExpr final {
  std::variant<int, std::string> value;
  explicit LiteralExpr(int value) noexcept;
  explicit LiteralExpr(std::string value) noexcept;
};
LiteralExprPtr createLiteralEPV(int value);
LiteralExprPtr createLiteralEPV(std::string value);

struct Expr final {
  AtomPtr atom;
  std::vector<ExprPtrVariant> exprs;
  explicit Expr(AtomPtr atom, std::vector<ExprPtrVariant> exprs) noexcept;
};
ExprPtrVariant createExprEPV(AtomPtr atom, std::vector<ExprPtrVariant> exprs);

} // namespace elisp::AST