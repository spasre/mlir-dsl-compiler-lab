add_library(mlir_dsl_passes
  Passes.cpp
  Canonicalize.cpp
  LowerToLLVM.cpp
)

target_include_directories(mlir_dsl_passes
  PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(mlir_dsl_passes
  PUBLIC
    mlir_dsl_ast
    mlir_dsl_support
)
