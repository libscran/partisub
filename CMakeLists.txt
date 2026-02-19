cmake_minimum_required(VERSION 3.14)

project(partisub
    VERSION 0.1.0
    DESCRIPTION "Subsampling within partitions"
    LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# Library
add_library(partisub INTERFACE)
add_library(libscran::partisub ALIAS partisub)

target_include_directories(partisub INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/partisub>)
target_compile_features(partisub INTERFACE cxx_std_17)

# Dependencies
option(NENESUB_FETCH_EXTERN "Automatically fetch partisub's external dependencies." ON)
if(NENESUB_FETCH_EXTERN)
    add_subdirectory(extern)
else()
    find_package(ltla_aarand 1.1.0 CONFIG REQUIRED)
    find_package(ltla_sanisizer 0.1.0 CONFIG REQUIRED)
endif()

target_link_libraries(partisub INTERFACE ltla::aarand ltla::sanisizer)

# Tests
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    option(NENESUB_TESTS "Build partisub's test suite." ON)
else()
    option(NENESUB_TESTS "Build partisub's test suite." OFF)
endif()

if(NENESUB_TESTS)
    include(CTest)
    if(BUILD_TESTING)
        add_subdirectory(tests)
    endif() 
endif()

# Install
install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/partisub)

install(TARGETS partisub
    EXPORT partisubTargets)

install(EXPORT partisubTargets
    FILE libscran_partisubTargets.cmake
    NAMESPACE libscran::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libscran_partisub)

configure_package_config_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake/Config.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/libscran_partisubConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libscran_partisub)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/libscran_partisubConfigVersion.cmake"
    COMPATIBILITY SameMajorVersion)

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/libscran_partisubConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/libscran_partisubConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libscran_partisub)
