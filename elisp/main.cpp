#include "elisp/Compiler/Compiler.hpp"
#include "elisp/Compiler/CompilerFlags.hpp"
#include <config.hpp>

#include <boost/program_options.hpp>
#include <cstdlib>
#include <iostream>

namespace fs = std::filesystem;
namespace po = boost::program_options;

void conflicting_options(const po::variables_map &vm, const char *opt1,
                         const char *opt2) {
  if (vm.count(opt1) && !vm[opt1].defaulted() && vm.count(opt2) &&
      !vm[opt2].defaulted())
    throw std::logic_error(std::string("Conflicting options '") + opt1 +
                           "' and '" + opt2 + "'.");
}

int main(int argc, char *argv[]) {
  po::options_description visible("OPTIONS");
  po::options_description hidden("HIDDEN");

  // clang-format off
  visible.add_options()
    ("help", "produce help message")
    ("version", "print version information")
    ("parse", "run the parser & semantics stage")
    ("interpret", "interpret given code (default)")
    ("libs_path", po::value<std::string>()->value_name("<libs_path>")->default_value("."), "path to the functions' definitions")
 ;
  hidden.add_options()
    ("inputs", po::value<std::string>());
  // clang-format on

  po::positional_options_description desc_pos;
  desc_pos.add("inputs", 1);
  po::options_description all;
  all.add(visible).add(hidden);

  po::variables_map vm;
  try {
    po::store(po::command_line_parser(argc, argv)
                  .options(all)
                  .positional(desc_pos)
                  .run(),
              vm);
  } catch (po::error &e) {
    return EXIT_FAILURE;
  }
  po::notify(vm);

  conflicting_options(vm, "parse", "interpret");

  if (vm.count("help")) {
    std::cout << "OVERVIEW: " << PROJECT_NAME << " interpreter\n"
              << std::endl;
    std::cout << "USAGE: " << PROJECT_NAME << " [options] file\n" << std::endl;
    std::cout << visible << std::endl;
    return EXIT_SUCCESS;
  } else if (vm.count("version")) {
    std::cout << PROJECT_NAME << " version " << PROJECT_VERSION << std::endl;
    return EXIT_SUCCESS;
  } else if (vm.count("inputs")) {
    auto flags = std::make_unique<elisp::Compiler::CompilerFlags>();
    flags->setExecutionMode(
        vm.count("parse")
            ? elisp::Compiler::ExecutionMode::PARSE
            : elisp::Compiler::ExecutionMode::INTERPRET);
    flags->setLibsPath(vm["libs_path"].as<std::string>());
    auto compiler = std::make_unique<elisp::Compiler::Compiler>(flags.get());

    auto path = fs::path(vm["inputs"].as<std::string>());
    compiler->run(path);
  } else {
  	return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}