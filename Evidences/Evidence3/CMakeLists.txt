cmake_minimum_required(VERSION 3.16)
project(Evidence3 LANGUAGES CXX)

add_executable(Evidence3 main.cpp)
add_executable(Evidence3Tests tests.cpp)
target_compile_features(Evidence3 PRIVATE cxx_std_20)
target_compile_features(Evidence3Tests PRIVATE cxx_std_20)

enable_testing()
add_test(NAME Evidence3Structures COMMAND Evidence3Tests)
