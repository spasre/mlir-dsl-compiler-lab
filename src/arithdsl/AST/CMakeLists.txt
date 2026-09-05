add_library(mlir_dsl_ast
    AST.cpp
    ASTPrinter.cpp
)

target_include_directories(mlir_dsl_ast
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)
