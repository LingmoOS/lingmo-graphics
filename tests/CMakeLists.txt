# SPDX-FileCopyrightText: 2026 LingmoOS Contributors
# SPDX-License-Identifier: GPL-3.0-or-later

find_package(GTest REQUIRED)

add_executable(lingmo-graphics-core-tests core_tests.cpp)
target_link_libraries(lingmo-graphics-core-tests PRIVATE Lingmo::Graphics GTest::gtest_main)
add_test(NAME lingmo-graphics-core-tests COMMAND lingmo-graphics-core-tests)

add_executable(lingmo-graphics-reference-tests reference_tests.cpp)
target_link_libraries(lingmo-graphics-reference-tests PRIVATE Lingmo::GraphicsReference GTest::gtest_main)
add_test(NAME lingmo-graphics-reference-tests COMMAND lingmo-graphics-reference-tests)
