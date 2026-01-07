#include "elisp/Compiler/Compiler.hpp"
#include "elisp/Compiler/Executor.hpp"
#include "elisp/Compiler/Interpreter/Interpreter.hpp"
#include "elisp/Parser/Parser.hpp"
#include "elisp/Parser/Scanner.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>

namespace elisp::Compiler {

auto parse(std::string_view filename, std::string_view source) {
  elisp::Scanner::Scanner scanner(filename, source);
  auto tokens = scanner.tokenize();

  elisp::Parser::Parser parser(std::move(tokens));
  return parser.parse();
}

void Compiler::run(const fs::path &file) {
  auto inputPath = fs::absolute(file);
  auto executionMode = flags->getExecutionMode();

  std::ifstream fstream{inputPath};
  std::ostringstream sstr;
  sstr << fstream.rdbuf();
  auto source = sstr.str();

  auto expr = parse(inputPath.filename().string(), source);

  if (executionMode != ExecutionMode::PARSE) {
    std::unique_ptr<Executor> executor = Executor::Create<elisp::Interpreter::Interpreter>(flags);
    auto result = executor->visit(expr);
    std::visit(Utils::select{
                   [&](const int &expr) { std::cout << expr; },
                   [&](const std::string &expr) { std::cout << expr; },
               },
               result);
    std::cout << std::endl;
  }
}

} // namespace elisp::Compiler