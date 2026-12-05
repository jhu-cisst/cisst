# SPDX-License-Identifier: MIT OR LicenseRef-CISST

project (sawNoComponents VERSION 1.5.0)

# Mirrors sawKeyboard/CMakeLists.txt: find_package(cisst 1.5 REQUIRED) with no COMPONENTS.
find_package (cisst 1.5 REQUIRED)
cisst_cpack_settings (
  VENDOR "JHU"
  MAINTAINER "test@example.org")

if ("cisstTestsDriver" IN_LIST CISST_LIBRARIES OR "cisst::cisstTestsDriver" IN_LIST cisst_LIBRARIES)
  message (FATAL_ERROR "No-COMPONENTS find_package(cisst) unexpectedly included cisstTestsDriver")
endif ()
