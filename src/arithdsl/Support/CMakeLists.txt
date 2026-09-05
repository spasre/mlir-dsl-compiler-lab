add_library(mlir_dsl_support
  Diagnostics.cpp
  Utils.cpp
)

target_include_directories(mlir_dsl_support
  PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)
