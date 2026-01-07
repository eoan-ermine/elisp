#pragma once

#include "elisp/AST/NodeTypes.hpp"
#include "elisp/AST/TreeWalkVisitor.hpp"

namespace elisp::Interpreter {

using namespace AST;

class NamesCollector : public TreeWalkVisitor {
public:
  explicit NamesCollector() = default;

  const std::vector<std::string_view>& getLibNames() const;

private:
  void visitAtom(const AST::AtomPtr &atom) override;

  std::vector<std::string_view> libs;
};

} // namespace elisp::Interpreter