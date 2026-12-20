cmake_minimum_required(VERSION 3.16)
project(net_fault_correlator VERSION 1.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

add_library(faultdiag_core
    src/correlator.cpp
)
target_include_directories(faultdiag_core PUBLIC include)

add_executable(fault_diag src/main.cpp)
target_link_libraries(fault_diag PRIVATE faultdiag_core)

enable_testing()
add_executable(faultdiag_tests tests/test_faultdiag.cpp)
target_link_libraries(faultdiag_tests PRIVATE faultdiag_core)
add_test(NAME FaultCorrelatorTests COMMAND faultdiag_tests)
