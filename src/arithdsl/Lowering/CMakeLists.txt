add_library(mlir_dsl_lowering
  Lowering.cpp
)

target_include_directories(mlir_dsl_lowering
  PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(mlir_dsl_lowering
  PUBLIC
    mlir_dsl_ast
    mlir_dsl_support
)
