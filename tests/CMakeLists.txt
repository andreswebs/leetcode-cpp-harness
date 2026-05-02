add_executable(harness_tests
    test_main.cpp
    test_parse_print.cpp
    test_destructors.cpp
    test_run.cpp
)
target_compile_features(harness_tests PRIVATE cxx_std_23)
target_compile_definitions(harness_tests PRIVATE LC_LOCAL)
target_include_directories(harness_tests PRIVATE ${CMAKE_SOURCE_DIR})
target_compile_options(harness_tests PRIVATE
    -g -fsanitize=address,undefined -fno-omit-frame-pointer
    -Wall -Wextra -Wpedantic
)
target_link_options(harness_tests PRIVATE
    -fsanitize=address,undefined
)

add_test(NAME harness_tests COMMAND harness_tests)
