# Unit tests running on the host. This is a separate project, because the root
# CMakeLists.txt always sets up ESP-IDF and the cross compiler.
cmake_minimum_required(VERSION 3.16)
project(lcdclock_unit_tests LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Debug symbols are required for stepping through the tests
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

include(FetchContent)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        063de7e9578f82b369302001269680b4b1553359  # v1.18.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

set(COMPONENTS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../components)

add_executable(version_test
    ${COMPONENTS_DIR}/ota_client/Version.cxx
    ${COMPONENTS_DIR}/ota_client/Version.cpp
)
target_include_directories(version_test PRIVATE ${COMPONENTS_DIR}/ota_client)
target_compile_options(version_test PRIVATE -Wall -Wextra -Werror)
target_link_libraries(version_test PRIVATE GTest::gtest_main)
gtest_discover_tests(version_test)
