add_executable(tests_run
  test_shapes.cpp
)
target_link_libraries(tests_run PRIVATE opera4_lib gtest_main)
include(GoogleTest)
gtest_discover_tests(tests_run)
