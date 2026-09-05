add_library(mlir_dsl_parser
    Parser.cpp
)

target_include_directories(mlir_dsl_parser
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(mlir_dsl_parser
    PUBLIC
        mlir_dsl_ast
        mlir_dsl_lexer
)
