# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2006-2026 Johns Hopkins University

cmake_minimum_required (VERSION 3.16)

# create a list of libraries needed for this project
set (REQUIRED_CISST_LIBRARIES cisstCommon cisstVector cisstOSAbstraction cisstMultiTask cisstStereoVision)

# find cisst and make sure the required libraries have been compiled
find_package (cisst REQUIRED ${REQUIRED_CISST_LIBRARIES})

if (cisst_FOUND)

  add_executable (svlExExposureCorrection exposurecorrection.cpp)
  set_property (TARGET svlExExposureCorrection PROPERTY FOLDER "cisstStereoVision/examples")
  target_link_libraries (svlExExposureCorrection ${REQUIRED_CISST_LIBRARIES})

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)
