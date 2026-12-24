# AXIOM++ COMPILER
# CMake Configuration

cmake_minimum_required(VERSION 3.20)
project(AxiomCompiler VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Find LLVM
find_package(LLVM 15 REQUIRED CONFIG)

if(LLVM_FOUND)
    message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
    message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")
    include_directories(${LLVM_INCLUDE_DIRS})
    add_definitions(${LLVM_DEFINITIONS})
    list(APPEND CMAKE_MODULE_PATH ${LLVM_CMAKE_DIR})
    include(AddLLVM)
else()
    message(WARNING "LLVM not found. Codegen will be disabled.")
endif()

# Source files
set(SOURCES
    src/main.cpp
    src/driver.cpp
    src/lexer/Lexer.cpp
    src/parser/Parser.cpp
    src/parser/ASTBuilder.cpp
    src/semantic/SemanticAnalyzer.cpp
    src/semantic/TypeChecker.cpp
    src/codegen/CodeGenVisitor.cpp
    src/codegen/LLVMBackend.cpp
)

set(HEADERS
    include/axiom/lexer/Token.h
    include/axiom/lexer/Lexer.h
    include/axiom/lexer/Keywords.h
    include/axiom/parser/AST.h
    include/axiom/parser/Parser.h
    include/axiom/parser/Nodes.h
    include/axiom/semantic/SemanticAnalyzer.h
    include/axiom/semantic/TypeChecker.h
    include/axiom/semantic/TypeSystem.h
    include/axiom/codegen/CodeGenVisitor.h
    include/axiom/codegen/LLVMBackend.h
    include/axiom/runtime/Memory.h
)

# Create executable
add_executable(axiomc ${SOURCES} ${HEADERS})

# Link LLVM libraries
if(LLVM_FOUND)
    llvm_map_components_to_libnames(LLVM_LIBRARIES 
        core 
        executionengine 
        interpreter 
        codegen 
        analysis 
        target 
        transformutils 
        instcombine 
        scalaropts 
        aggressive
        lto
    )
    target_link_libraries(axiomc PRIVATE ${LLVM_LIBRARIES})
endif()

# Include directories
target_include_directories(axiomc PRIVATE 
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
)

# Compiler flags
target_compile_options(axiomc PRIVATE
    -Wall -Wextra -Wpedantic
    -Werror=return-type
    -Werror=uninitialized
)

# Install
install(TARGETS axiomc DESTINATION bin)
install(FILES ${HEADERS} DESTINATION include/axiom)

# Tests
enable_testing()
add_subdirectory(tests)
