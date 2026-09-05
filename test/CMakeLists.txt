add_test(
  NAME arithdslc_input1
  COMMAND arithdslc ${CMAKE_SOURCE_DIR}/test/inputs/input1.dsl
)

add_test(
  NAME arithdslc_input2
  COMMAND arithdslc ${CMAKE_SOURCE_DIR}/test/inputs/input2.dsl
)
