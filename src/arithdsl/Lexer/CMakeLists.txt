add_library(mlir_dsl_lexer
    Lexer.cpp
)

target_include_directories(mlir_dsl_lexer
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)
