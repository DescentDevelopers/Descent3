set(CMAKE_FOLDER "tests")

add_executable(vertex_upload_tests vertex_upload_tests.cpp)
target_include_directories(vertex_upload_tests PRIVATE ..)
target_link_libraries(vertex_upload_tests GTest::gtest_main)
gtest_discover_tests(vertex_upload_tests)
