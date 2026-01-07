#pragma once

#include "elisp/AST/NodeTypes.hpp"

#include <initializer_list>
#include <string_view>
#include <vector>

namespace elisp::Parser {

using elisp::Types::Token;

using AST::ExprPtrVariant;

class Parser {
public:
  explicit Parser(const std::vector<Token> &tokens);

  ExprPtrVariant parse();

private:
  ExprPtrVariant expr();
  ExprPtrVariant nullExpr();
  ExprPtrVariant literalExpr();
  AST::AtomPtr atom();

  void advance() noexcept;
  Token getTokenAdvance() noexcept;
  Token consumeOrError(Token::Type tType, std::string_view errorMessage);
  [[nodiscard]] Token::Type getCurrentTokenType() const noexcept;
  [[nodiscard]] bool isEOF() const noexcept;
  [[nodiscard]] bool match(Token::Type type) const noexcept;
  [[nodiscard]] bool
  match(std::initializer_list<Token::Type> types) const noexcept;
  [[nodiscard]] bool matchNext(Token::Type type) noexcept;
  [[nodiscard]] Token peek() const noexcept;

private:
  const std::vector<Token> &tokens;
  std::vector<Token>::const_iterator currentIter;
};

} // namespace elisp::Parser