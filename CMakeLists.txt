
cmake_minimum_required(VERSION 3.20)
project(FakeWinlockerDemo LANGUAGES CXX)

add_executable(FakeWinlockerDemo WIN32 src/main.cpp)

target_compile_features(FakeWinlockerDemo PRIVATE cxx_std_17)
target_compile_options(FakeWinlockerDemo PRIVATE /utf-8)
