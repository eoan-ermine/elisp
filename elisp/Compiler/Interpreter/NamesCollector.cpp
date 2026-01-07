#include "elisp/Compiler/Interpreter/NamesCollector.hpp"

namespace elisp::Interpreter {

void NamesCollector::visitAtom(const AST::AtomPtr &atom) {
  libs.push_back(atom->token.getLexeme());
}

const std::vector<std::string_view> &NamesCollector::getLibNames() const {
	return libs;
}

} // namespace elisp::Interpreter
