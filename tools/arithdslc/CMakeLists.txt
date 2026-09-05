add_executable(arithdslc
    main.cpp
)

target_include_directories(arithdslc
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(arithdslc
    PRIVATE
        mlir_dsl_main
        mlir_dsl_ast
        mlir_dsl_parser
        mlir_dsl_lexer
        mlir_dsl_lowering
        mlir_dsl_passes
        mlir_dsl_support
)
