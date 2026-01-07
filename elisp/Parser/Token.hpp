#pragma once

#include "elisp/Utils/FilePos.hpp"

#include <functional>
#include <string>
#include <string_view>

namespace elisp::Types {

class Token {
public:
  enum class Type {
    IDENT = 1,
    LEFT_PAREN = 2,
    RIGHT_PAREN = 3,
    NULL_ = 4,
    NUMBER = 5,
    STRING = 6,
    EOF_ = 100,
    ERROR = 666
  };

  /**
   * Constructor for Token class.
   *
   * @param type the type of the token
   * @param str the string representation of the token
   * @param line the line number where the token appears
   * @param line the char number where the token appears
   *
   * @return None
   *
   * @throws None
   */
  constexpr Token(Type type, std::string_view str, Utils::FilePos s_pos,
                  Utils::FilePos e_pos) noexcept
      : type(type), lexeme(str), s_pos(s_pos), e_pos(e_pos) {}

  /**
   * Check if the token represents an error.
   *
   * @return true if the token represents an error, false otherwise
   *
   * @throws None
   */
  constexpr bool isError() const noexcept { return type == Type::ERROR; }

  /**
   * Get the type of the token.
   *
   * @return the type of the token
   *
   * @throws None
   */
  constexpr Type getType() const noexcept { return type; }

  /**
   * Get the lexeme of the token.
   *
   * @return the lexeme of the token
   *
   * @throws None
   */
  constexpr std::string_view getLexeme() const noexcept { return lexeme; }

  /**
   * Get the start position of the token.
   *
   * @return the position of the token
   *
   * @throws None
   */
  constexpr Utils::FilePos getStartPos() const noexcept { return s_pos; }

  /**
   * Get the end position of the token.
   *
   * @return the position of the token
   *
   * @throws None
   */
  constexpr Utils::FilePos getEndPos() const noexcept { return e_pos; }

  /**
   * Converts the token to a string.
   *
   * @return the string representation of the token
   */
  constexpr std::string toString() const {
    if (type == Token::Type::EOF_)
      return "EOF";

    return {lexeme.data(), lexeme.size()};
  }

  constexpr auto operator==(const Token &rhs) const noexcept {
    return lexeme == rhs.lexeme;
  }

  constexpr auto operator<=>(const Token &rhs) const noexcept {
    return lexeme <=> rhs.lexeme;
  }

private:
  std::string_view lexeme;
  Utils::FilePos s_pos, e_pos;
  Type type;
};

} // namespace elisp::Types

template <> struct std::hash<elisp::Types::Token> {
  std::size_t operator()(const elisp::Types::Token &token) const noexcept {
    return std::hash<std::string_view>()(token.getLexeme());
  }
};