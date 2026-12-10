set(TEST_DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/test_data")
set(TEST_DATA_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/test_data")

add_custom_target(copy_sp_csvreader_test_data ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${TEST_DATA_DIR}"
            "${TEST_DATA_OUTPUT_DIR}"
    COMMENT "Mirroring test data directory to build folder..."
)

add_seraphic_phoenix_test(TestCSVReaderInit       sp_init.c)
add_seraphic_phoenix_test(TestCSVReaderSimpleTest sp_simple_test.c)
add_seraphic_phoenix_test(TestCSVReaderCommented  sp_commented.c)