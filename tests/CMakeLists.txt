add_executable(runTests test_list.cpp)
target_include_directories(runTests PRIVATE ../src)
target_link_libraries(runTests gtest gtest_main pthread)
add_test(NAME runTests COMMAND runTests)
