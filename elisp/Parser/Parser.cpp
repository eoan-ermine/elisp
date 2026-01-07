#include "elisp/Parser/Parser.hpp"
#include "elisp/AST/NodeTypes.hpp"
#include "elisp/Parser/Token.hpp"
#include <charconv>
#include <stdexcept>

namespace elisp::Parser {

using elisp::Types::Token;

using AST::ExprPtrVariant;

Parser::Parser(const std::vector<Token> &tokens)
    : tokens(tokens) {
  this->currentIter = this->tokens.begin();
}

AST::ExprPtrVariant Parser::parse() { return expr(); }

AST::ExprPtrVariant Parser::expr() {
	consumeOrError(Token::Type::LEFT_PAREN, "Expect '(' in expression");

	if (match(Token::Type::NULL_)) {
		auto null_expr = nullExpr();
		consumeOrError(Token::Type::RIGHT_PAREN, "Expect ')' in expression (null-expr)");
		return std::move(null_expr);
	}

	auto atom_ = atom();
  std::vector<ExprPtrVariant> exprs;

  while (true) {
    bool left_paren = match(Token::Type::LEFT_PAREN);
    bool number = match(Token::Type::NUMBER);
    bool string = match(Token::Type::STRING);

    AST::ExprPtrVariant expr_;
    if (left_paren) {
      expr_ = expr();
    } else if (number || string) {
      expr_ = literalExpr();
    } else {
      break;
    }
    exprs.push_back(std::move(expr_));
  }

	consumeOrError(Token::Type::RIGHT_PAREN, "Expect ')' in expression (expr)");

	return AST::createExprEPV(std::move(atom_), std::move(exprs));
}

AST::ExprPtrVariant Parser::nullExpr() {
	advance();
	return AST::createNullEPV();
}

AST::ExprPtrVariant Parser::literalExpr() {
  auto token = getTokenAdvance();

  if (token.getType() == Token::Type::NUMBER) {
    auto view = token.getLexeme();
    int result{};
    auto [ptr, ec] = std::from_chars(view.begin(), view.end(), result);

    if (ec == std::errc())
      return AST::createLiteralEPV(result);

    throw std::runtime_error{"Literal is not a number"};
  } else if (token.getType() == Token::Type::STRING) {
    return AST::createLiteralEPV(std::string{token.getLexeme()});
  }

  throw std::runtime_error{"Wrong literal expression"};
}

AST::AtomPtr Parser::atom() {
  auto token = getTokenAdvance();
  return AST::createAtomP(std::move(token));
}

void Parser::advance() noexcept {
  if (!isEOF())
    ++currentIter;
}

Token Parser::getTokenAdvance() noexcept {
  Token token = peek();
  advance();
  return token;
}

Token Parser::consumeOrError(Token::Type tType, std::string_view errorMessage) {
  if (getCurrentTokenType() == tType)
    return getTokenAdvance();
  throw std::runtime_error(std::string(errorMessage) + ", got: " + peek().toString());
}

[[nodiscard]] Token::Type Parser::getCurrentTokenType() const noexcept {
  return currentIter->getType();
}

[[nodiscard]] bool Parser::isEOF() const noexcept {
  return peek().getType() == Token::Type::EOF_;
}

[[nodiscard]] bool Parser::match(Token::Type type) const noexcept {
  if (type == getCurrentTokenType()) {
    return true;
  }
  return false;
}

[[nodiscard]] bool
Parser::match(std::initializer_list<Token::Type> types) const noexcept {
  auto currentType = getCurrentTokenType();
  return std::any_of(types.begin(), types.end(),
                     [currentType](const auto &x) { return x == currentType; });
}

[[nodiscard]] bool Parser::matchNext(Token::Type type) noexcept {
  advance();
  bool res = match(type);
  --currentIter;
  return res;
}

[[nodiscard]] Token Parser::peek() const noexcept { return *currentIter; };

}