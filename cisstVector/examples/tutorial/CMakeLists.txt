# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2003-2026 Johns Hopkins University

cmake_minimum_required (VERSION 3.16)

# create a list of libraries needed for this project
set (REQUIRED_CISST_LIBRARIES cisstCommon cisstVector)

# find cisst and make sure the required libraries have been compiled
find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES})

if (cisst_FOUND)

  add_executable (vctExTutorial
                  main.cpp
                  ExampleFrame.h
                  ExampleCommon.h
                  ExampleReference.h
                  ExampleReferences.h
                  ExampleReferenceFixedSize.h
                  ExampleDynamic.h
                  ExampleFixedSizeFunctions.h
                  ExampleDynamicFunctions.h
                  ExampleSTL.h
                  ExampleMatrix.h
                  )
  set_property (TARGET vctExTutorial PROPERTY FOLDER "cisstVector/examples")

  # link against cisst libraries (and dependencies)
  target_link_libraries (vctExTutorial ${REQUIRED_CISST_LIBRARIES})

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)
