cmake_minimum_required(VERSION 3.24)
project(week1_lab LANGUAGES CXX)

# Executable
add_executable(main app/main.cpp src/utils.cpp)
target_include_directories(main PRIVATE include)
target_compile_features(main PRIVATE cxx_std_20)

# Tests
enable_testing()
add_executable(unit_tests tests/tests.cpp src/utils.cpp)
target_include_directories(unit_tests PRIVATE include)
add_test(NAME unit_tests COMMAND unit_tests)

# RAII 
add_executable(raii_demo app/raii_demo.cpp src/raii_fd.cpp)
target_include_directories(raii_demo PRIVATE include)
target_compile_features(raii_demo PRIVATE cxx_std_20)

# RAII tests 
add_executable(raii_tests tests/raii_tests.cpp src/raii_fd.cpp)
target_include_directories(raii_tests PRIVATE include)
add_test(NAME raii_tests COMMAND raii_tests)