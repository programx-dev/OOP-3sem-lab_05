add_test(NAME lab_05_runs COMMAND lab_05)

find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    if(POLICY CMP0135)
        cmake_policy(SET CMP0135 NEW)
    endif()
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(lab_05_tests test_tree.cpp test_selection.cpp)
target_link_libraries(lab_05_tests PRIVATE lab_05_lib GTest::gtest_main)
include(GoogleTest)
gtest_add_tests(TARGET lab_05_tests)
