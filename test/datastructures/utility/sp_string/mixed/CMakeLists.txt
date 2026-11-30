add_seraphic_phoenix_test(
    TestSPStringSwitch
    test_sps_switch.c
)

add_seraphic_phoenix_test(
    TestSPStringErase
    test_sps_erase.c
)

add_seraphic_phoenix_test(
    TestSPStringSubstring
    test_sps_substring.c
)

add_seraphic_phoenix_test(
    TestSPStringFind
    test_sps_find.c
)

add_seraphic_phoenix_test(
    TestSPStringEquals
    test_sps_equals.c
)

add_seraphic_phoenix_test(
    TestSPStringReplace
    test_sps_replace.c
)

add_seraphic_phoenix_test(
    TestSPStringReplaceAll
    test_sps_replace_all.c
)



set(TEST_DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/data")
set(TEST_DATA_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/data")

add_custom_target(copy_sps_test_data ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${TEST_DATA_DIR}"
            "${TEST_DATA_OUTPUT_DIR}"
    COMMENT "Mirroring test data directory to build folder..."
)