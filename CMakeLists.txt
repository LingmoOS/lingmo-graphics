# SPDX-FileCopyrightText: 2026 LingmoOS Contributors
# SPDX-License-Identifier: GPL-3.0-or-later

cmake_minimum_required(VERSION 3.20)

project(LingmoGraphics
    VERSION 0.1.0
    DESCRIPTION "CSS-style theming engine with reference widgets for LingmoOS"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(LINGMO_GRAPHICS_BUILD_TESTS "Build the test suite" ON)
option(LINGMO_GRAPHICS_BUILD_DEMO "Build the software rendering demo" ON)

add_subdirectory(src)

if (LINGMO_GRAPHICS_BUILD_DEMO)
    add_subdirectory(examples/demo)
endif ()

if (LINGMO_GRAPHICS_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif ()

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES LICENSE DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/lingmo-graphics)

set(LINGMO_GRAPHICS_CMAKE_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/LingmoGraphics)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/LingmoGraphicsConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/LingmoGraphicsConfig.cmake
    INSTALL_DESTINATION ${LINGMO_GRAPHICS_CMAKE_DIR})

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/LingmoGraphicsConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)

install(EXPORT LingmoGraphicsTargets
    NAMESPACE Lingmo::
    DESTINATION ${LINGMO_GRAPHICS_CMAKE_DIR})

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/LingmoGraphicsConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/LingmoGraphicsConfigVersion.cmake
    DESTINATION ${LINGMO_GRAPHICS_CMAKE_DIR})
