add_library(mlir_dsl_main
  CompilerDriver.cpp
  toy_main.cpp
)

target_include_directories(mlir_dsl_main
  PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(mlir_dsl_main
  PUBLIC
    mlir_dsl_ast
    mlir_dsl_parser
    mlir_dsl_passes
    mlir_dsl_lowering
)
