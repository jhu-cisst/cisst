# SPDX-License-Identifier: MIT OR LicenseRef-CISST

cmake_minimum_required (VERSION 3.16)
project (cisstInTreeConsumer LANGUAGES C CXX)

# Simulate cisst-saw superbuild: add_subdirectory(cisst) followed by sibling
# SAW components calling find_package(cisst) with and without COMPONENTS.
get_filename_component (_default_cisst_source "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)
set (CISST_SOURCE_DIR "${_default_cisst_source}" CACHE PATH "Path to cisst source tree")

set (cisst_DIR "${CMAKE_CURRENT_BINARY_DIR}/cisst")
set (CISST_LIBRARY_INSTALL_SUFFIX "lib")
add_subdirectory ("${CISST_SOURCE_DIR}" cisst)

add_subdirectory (saw_no_components)
add_subdirectory (saw_core)
add_subdirectory (saw_qt)
add_subdirectory (saw_tests)
