# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2003-2026 Johns Hopkins University

cmake_minimum_required (VERSION 3.16)

# create a list of libraries needed for this project
set (REQUIRED_CISST_LIBRARIES cisstCommon cisstVector cisstVectorQt)

# find cisst and make sure the required libraries have been compiled
find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES})

if (cisst_FOUND)

  include_directories (${CMAKE_CURRENT_BINARY_DIR})

  set (CMAKE_AUTOMOC ON)

  add_executable (vctExQtWidgets
                  main.cpp
                  ExampleClass.h
                  ExampleClass.cpp
                  )
  set_property (TARGET vctExQtWidgets PROPERTY FOLDER "cisstVector/examples")

  # link against cisst libraries (and dependencies)
  target_link_libraries (vctExQtWidgets ${REQUIRED_CISST_LIBRARIES})

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)
