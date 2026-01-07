cmake_minimum_required(VERSION 3.5)
project(elisp VERSION 0.0.1)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(AST_SOURCES
    elisp/AST/ASTVisitor.hpp 
    elisp/AST/NodeTypes.cpp elisp/AST/NodeTypes.hpp
    elisp/AST/TreeWalkVisitor.hpp
)

set(COMPILER_SOURCES
    elisp/Compiler/Interpreter/Interpreter.cpp elisp/Compiler/Interpreter/Interpreter.hpp
    elisp/Compiler/Interpreter/NamesCollector.cpp elisp/Compiler/Interpreter/NamesCollector.hpp
    elisp/Compiler/Compiler.cpp elisp/Compiler/Compiler.hpp
    elisp/Compiler/CompilerFlags.cpp elisp/Compiler/CompilerFlags.hpp
)

set(PARSER_SOURCES
    elisp/Parser/Parser.cpp elisp/Parser/Parser.hpp
    elisp/Parser/Scanner.cpp elisp/Parser/Scanner.hpp
    elisp/Parser/Token.hpp
)

set(UTILS_SOURCES
    elisp/Utils/FilePos.hpp
    elisp/Utils/Select.hpp
    elisp/Utils/Unreachable.hpp
)

set(ALL_SOURCES
    ${AST_SOURCES}
    ${COMPILER_SOURCES}
    ${PARSER_SOURCES}
    ${UTILS_SOURCES}
)

if (NOT DISABLE_BUILDING_EXECUTABLE)
    add_executable(${PROJECT_NAME} elisp/main.cpp ${ALL_SOURCES})
    target_include_directories(${PROJECT_NAME} PRIVATE .)

    target_sources(${PROJECT_NAME} PUBLIC
        FILE_SET public_headers
        TYPE HEADERS
        BASE_DIRS elisp
        FILES elisp/AST/NodeTypes.hpp elisp/Parser/Token.hpp elisp/Utils/FilePos.hpp
    )

    find_package(Boost 1.74 REQUIRED COMPONENTS program_options)

    target_include_directories(${PROJECT_NAME} PRIVATE .)
    if (TARGET Boost::boost)
        target_link_libraries(${PROJECT_NAME} PUBLIC Boost::boost)
        target_link_libraries(${PROJECT_NAME} PUBLIC Boost::program_options)
    else()
        target_include_directories(${PROJECT_NAME} PUBLIC ${Boost_INCLUDE_DIRS})
        target_link_libraries(${PROJECT_NAME} PUBLIC ${Boost_LIBRARIES})
    endif()

    configure_file(elisp/config.hpp.in config.hpp @ONLY)
    include_directories(${CMAKE_CURRENT_BINARY_DIR})

    include(GNUInstallDirs)
    install(TARGETS ${PROJECT_NAME})
    install(TARGETS ${PROJECT_NAME} FILE_SET public_headers DESTINATION include/elisp)
endif()