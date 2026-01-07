#include "elisp/Parser/Scanner.hpp"
#include "elisp/Utils/FilePos.hpp"

namespace elisp::Scanner {

Scanner::Scanner(std::string_view filename, std::string_view source)
    : filename(filename), start(source.data()), current(source.data()) {}

std::vector<Token> Scanner::tokenize() {
  std::vector<Token> tokens;
  while (!isEOL()) {
    tokens.emplace_back(tokenizeOne());
  }
  auto eof_pos = Utils::FilePos::UNKNOWN(filename);
  tokens.emplace_back(Token::Type::EOF_, "", eof_pos, eof_pos);
  return tokens;
}

Token Scanner::tokenizeOne() {
  skipWhitespace();
  start = current;

  char c = advance();
  switch (c) {
  case '(':
    return makeToken(Token::Type::LEFT_PAREN);
  case ')':
    return makeToken(Token::Type::RIGHT_PAREN);
  default:
    if (c == '-' ||
        (std::isdigit(c) && !(c == '0' && std::isdigit(peekNext())))) {
      return number();
    }
    if (c == '"' || c == '\'') {
      return string(c);
    }
    if (c != '(' && c != ')' && c != ' ') {
      return ident();
    }
    return makeError("Unknown character");
  }
}

Token Scanner::ident() {
  char next;
  while ((next = peek()) != '(' && next != ')' && next != ' ')
    advance();

  std::string_view view = {start, static_cast<size_t>(current - start)};
  auto it = keywords.find(view);
  if (it == keywords.end())
    return makeToken(Token::Type::IDENT);

  return makeToken(std::get<1>(*it));
}

Token Scanner::number() {
  while (std::isdigit(peek()))
    advance();

  return makeToken(Token::Type::NUMBER);
}

Token Scanner::string(char opening) {
  char next;
  while ((next = peek()) != opening) {
    advance();
  }
  advance();

  return makeToken(Token::Type::STRING);
}

bool Scanner::isEOL() { return *current == '\0'; }

char Scanner::advance() {
  col += 1;
  return *(current++);
}

char Scanner::peek() { return *current; }

char Scanner::peekNext() {
  if (isEOL())
    return '\0';
  return current[1];
}

bool Scanner::match(char expect) {
  if (isEOL())
    return false;
  if (peek() != expect)
    return false;
  advance();
  return true;
}

void Scanner::skipWhitespace() {
  for (;;) {
    char c = peek();
    switch (c) {
    case ' ':
    case '\r':
    case '\t':
      advance();
      break;
    case '\n':
      line++;
      col = 0;
      advance();
      break;
    default:
      return;
    }
  }
}

Token Scanner::makeToken(Token::Type type) {
  size_t tokenLength = static_cast<size_t>(current - start);
  auto s_pos =
      Utils::FilePos{filename, line, static_cast<int>(col - tokenLength)};
  auto e_pos = Utils::FilePos{filename, line, col};
  return {type, std::string_view{start, tokenLength}, s_pos, e_pos};
}

Token Scanner::makeError(std::string_view message) const {
  auto pos = Utils::FilePos{filename, line, col};
  return {Token::Type::ERROR, message, pos, pos};
}

} // namespace elisp::Scanner