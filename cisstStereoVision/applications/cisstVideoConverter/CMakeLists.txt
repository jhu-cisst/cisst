# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2014-2026 Johns Hopkins University

cmake_minimum_required (VERSION 3.16)

# create a list of libraries needed for this project
set (REQUIRED_CISST_LIBRARIES cisstCommon cisstVector cisstOSAbstraction cisstMultiTask cisstStereoVision)

# find cisst and make sure the required libraries have been compiled
find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES} QUIET)

if (cisst_FOUND)

  if (CISST_SVL_HAS_X11 OR WIN32)
    add_executable (cisstVideoConverter main.cpp)
    set_property (TARGET cisstVideoConverter PROPERTY FOLDER "cisstStereoVision/applications")
    target_link_libraries (cisstVideoConverter ${REQUIRED_CISST_LIBRARIES})

  else (CISST_SVL_HAS_X11 OR WIN32)
    message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires CISST_SVL_HAS_X11 or WIN32")
  endif (CISST_SVL_HAS_X11 OR WIN32)

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)
