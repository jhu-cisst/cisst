# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2003-2026 Johns Hopkins University

project (cisstTestsDriver)

# Force static link for this library
set (IS_SHARED STATIC)

cisst_add_library (LIBRARY cisstTestsDriver
                   SOURCE_FILES cisstTestMain.cpp
                                cisstTestParameters.cpp
                                cisstTestParameters.h)

set_property (TARGET cisstTestsDriver PROPERTY FOLDER "cisstCommon/tests")

target_link_libraries (cisstTestsDriver PUBLIC CppUnit::CppUnit)

# Create batch file to set path and then run python test program
# Syntax:  cisstTestsDriverPython <config> <python-file> <output-file>
if (WIN32)
  set (BATCH_TEST_FILE ${CMAKE_CURRENT_BINARY_DIR}/cisstTestsDriverPython.bat)
  file (WRITE ${BATCH_TEST_FILE} "@ECHO OFF\n")
  file (APPEND ${BATCH_TEST_FILE} "CALL ${cisst_BINARY_DIR}/cisstvars.bat %1\n")
  file (APPEND ${BATCH_TEST_FILE} "\"${Python_EXECUTABLE}\" %2 -d ${Python_EXECUTABLE} > %3\n")
endif (WIN32)
