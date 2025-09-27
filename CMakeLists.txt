cmake_minimum_required(VERSION 3.12)
project(views VERSION 1.0.0 LANGUAGES CXX)

# Set C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Generate compile commands for IDEs and language servers
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Compiler-specific options
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Enable testing
enable_testing()

# Find required packages
find_package(GTest QUIET)

# Create header-only library target
add_library(views INTERFACE)
target_include_directories(views INTERFACE 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(views INTERFACE cxx_std_17)

# Unit tests (only if GTest is found)
if(GTest_FOUND OR TARGET GTest::gtest)
    # Create test directory if it doesn't exist
    file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/tests)
    
    # Test executable
    add_executable(views_tests
        tests/views_tests.cpp
    )
    
    target_link_libraries(views_tests
        PRIVATE
        views
        GTest::gtest
        GTest::gtest_main
    )
    
    target_include_directories(views_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    
    # Register tests with CTest
    add_test(NAME ViewsUnitTests COMMAND views_tests)
    
    # Set test properties
    set_tests_properties(ViewsUnitTests PROPERTIES
        TIMEOUT 60
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    )
else()
    message(STATUS "GTest not found. Unit tests will not be built.")
    message(STATUS "To enable tests, install GTest or set GTest_ROOT")
endif()

# Optional: Install configuration
install(FILES views.hpp
    DESTINATION include
)

install(TARGETS views
    EXPORT viewsTargets
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
    INCLUDES DESTINATION include
)

# Create package configuration files
include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    viewsConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY AnyNewerVersion
)

install(EXPORT viewsTargets
    FILE viewsTargets.cmake
    DESTINATION lib/cmake/views
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/viewsConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/viewsConfig.cmake
    INSTALL_DESTINATION lib/cmake/views
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/viewsConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/viewsConfigVersion.cmake
    DESTINATION lib/cmake/views
)