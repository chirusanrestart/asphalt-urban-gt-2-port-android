cmake_minimum_required(VERSION 3.16)

project(portman_native_core LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(NOT DEFINED PSPRECOMP_SOURCE_DIR OR PSPRECOMP_SOURCE_DIR STREQUAL "")
    message(FATAL_ERROR
        "Set PSPRECOMP_SOURCE_DIR to the pinned psprecomp source directory.")
endif()

if(NOT EXISTS "${PSPRECOMP_SOURCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "PSPRECOMP_SOURCE_DIR does not contain psprecomp/CMakeLists.txt: ${PSPRECOMP_SOURCE_DIR}")
endif()

# The recompiler is a build-time host tool. This bootstrap builds on the host;
# Android cross-compilation will consume C emitted by that host tool later.
add_subdirectory(
    "${PSPRECOMP_SOURCE_DIR}"
    "${CMAKE_BINARY_DIR}/psprecomp"
    EXCLUDE_FROM_ALL
)

add_library(portman_core STATIC
    src/runtime.c
)

target_include_directories(portman_core
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(portman_core
    PUBLIC
        psprecomp
)

set_target_properties(portman_core PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

include(CTest)
if(BUILD_TESTING)
    add_executable(portman_runtime_test
        tests/runtime_test.c
    )
    target_link_libraries(portman_runtime_test PRIVATE portman_core)
    add_test(NAME portman_runtime_test COMMAND portman_runtime_test)
endif()
