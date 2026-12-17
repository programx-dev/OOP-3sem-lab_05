cmake_minimum_required(VERSION 3.20)
project(lab_05 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and LeakSanitizer" OFF)

add_library(lab_05_lib src/car.cpp src/car_selection.cpp src/tree.cpp)
target_include_directories(lab_05_lib PUBLIC src)
target_compile_options(lab_05_lib PUBLIC -Wall -Wextra -Wpedantic)

if(ENABLE_SANITIZERS)
    target_compile_options(lab_05_lib PUBLIC -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(lab_05_lib PUBLIC -fsanitize=address)
endif()

add_executable(lab_05 src/main.cpp)
target_link_libraries(lab_05 PRIVATE lab_05_lib)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
