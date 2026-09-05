cmake_minimum_required(VERSION 3.20)

project(mlir_dsl_compiler_lab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(MLIR_DSL_BUILD_TOOLS "Build command-line tools" ON)
option(MLIR_DSL_BUILD_TESTS "Build tests" ON)
option(MLIR_DSL_ENABLE_TABLEGEN "Enable MLIR TableGen generation for the custom dialect" OFF)

find_package(LLVM REQUIRED CONFIG)
find_package(MLIR REQUIRED CONFIG)

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Found MLIR at ${MLIR_DIR}")

list(APPEND CMAKE_MODULE_PATH
  "${LLVM_CMAKE_DIR}"
  "${MLIR_CMAKE_DIR}"
  "${CMAKE_CURRENT_SOURCE_DIR}/cmake"
)

include(TableGen)
include(AddLLVM)
include(AddMLIR)

include_directories(${LLVM_INCLUDE_DIRS})
include_directories(${MLIR_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_subdirectory(dialect)
add_subdirectory(src)

if(MLIR_DSL_BUILD_TOOLS)
  add_subdirectory(tools)
endif()

if(MLIR_DSL_BUILD_TESTS)
  enable_testing()
  add_subdirectory(test)
endif()
