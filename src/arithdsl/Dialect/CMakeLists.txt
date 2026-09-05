add_library(mlir_dsl_dialect
  ArithDSLDialect.cpp
  ArithDSLOps.cpp
  ArithDSLTypes.cpp
)

target_include_directories(mlir_dsl_dialect
  PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(mlir_dsl_dialect
  PUBLIC
    MLIRIR
)

if(MLIR_DSL_ENABLE_TABLEGEN)
  target_compile_definitions(mlir_dsl_dialect
    PRIVATE
      MLIR_DSL_ENABLE_TABLEGEN=1
  )
  add_dependencies(mlir_dsl_dialect
    ArithDSLDialectIncGen
    ArithDSLOpsIncGen
  )
  target_include_directories(mlir_dsl_dialect
    PRIVATE
      ${CMAKE_BINARY_DIR}/dialect/ArithDSL
  )
endif()
