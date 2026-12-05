# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2014-2026 Johns Hopkins University

# [doc-cmake-start]
cmake_minimum_required (VERSION 3.16)

# create a list of libraries needed for this project
set (REQUIRED_CISST_LIBRARIES cisstCommon cisstVector cisstOSAbstraction cisstMultiTask cisstStereoVision)

# find cisst and make sure the required libraries have been compiled
find_package (cisst REQUIRED ${REQUIRED_CISST_LIBRARIES})

if (cisst_FOUND)

  add_executable (svlExTutorial5
                  CMyEventHandler2.h
                  CMyEventHandler2.cpp
                  main.cpp
                  )

  set_property (TARGET svlExTutorial5 PROPERTY FOLDER "cisstStereoVision/examples")
  target_link_libraries (svlExTutorial5 ${REQUIRED_CISST_LIBRARIES})

  # Copy media files to the build directory
#  configure_file (${CMAKE_SOURCE_DIR}/wall.bmp ${CMAKE_BINARY_DIR}/wall.bmp COPYONLY)
#  configure_file (${CMAKE_SOURCE_DIR}/xray.avi ${CMAKE_BINARY_DIR}/xray.avi COPYONLY)

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)
# [doc-cmake-end]
