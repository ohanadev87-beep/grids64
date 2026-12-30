cmake_minimum_required(VERSION 3.20)
project(grids64 VERSION 0.1.0 LANGUAGES CXX)

option(GRIDS64_BUILD_TESTS "Build Grids64 tests" ON)

add_library(grids64
    src/sequencer.cpp
    src/parameter_registry.cpp
    src/c_api.cpp
)
target_include_directories(grids64 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(grids64 PUBLIC cxx_std_20)
set_target_properties(grids64 PROPERTIES POSITION_INDEPENDENT_CODE ON)

if(GRIDS64_BUILD_TESTS)
    enable_testing()
    add_executable(grids64_tests tests/test_sequencer.cpp)
    target_link_libraries(grids64_tests PRIVATE grids64)
    add_test(NAME grids64_tests COMMAND grids64_tests)
endif()
