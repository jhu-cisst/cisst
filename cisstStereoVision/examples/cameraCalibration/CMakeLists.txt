# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2006-2026 Johns Hopkins University

# create a list of libraries needed for this project
set (REQUIRED_CISST_LIBRARIES cisstCommon cisstVector cisstOSAbstraction cisstMultiTask cisstStereoVision)

# find cisst and make sure the required libraries have been compiled
find_package (cisst REQUIRED ${REQUIRED_CISST_LIBRARIES})

if (cisst_FOUND)

  IF(CISST_SVL_HAS_OPENCV2)
    add_executable (svlExCameraCalibration cameraCalibration.cpp)
    target_link_libraries (svlExCameraCalibration ${REQUIRED_CISST_LIBRARIES})
  ENDIF(CISST_SVL_HAS_OPENCV2)

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)

