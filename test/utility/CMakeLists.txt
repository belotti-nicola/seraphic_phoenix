add_library(sp_test_utils STATIC 
    src/string_gen.c
    src/string_builder.c
    src/string_recipe.c
    src/test_cases.c
    src/test_files.c
    src/string_gen_utility.c
    src/string_fun_utility.c
    src/string_allocator.c
    src/test_utils.c
)

add_library(sp::test_utils ALIAS sp_test_utils)

target_include_directories(sp_test_utils
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
        ${CMAKE_SOURCE_DIR}/include/internal/sp_utils
)