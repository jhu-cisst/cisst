# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2012-2026 Johns Hopkins University

# create a list of libraries needed for this project
set (REQUIRED_CISST_LIBRARIES cisstCommon cisstVector cisstOSAbstraction cisstMultiTask cisstMultiTaskQt)

# find cisst and make sure the required libraries have been compiled
find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES})

if (cisst_FOUND)

  # Qt examples
  if (CISST_HAS_QT)

    # shared components used by either example
    include_directories (${CMAKE_CURRENT_SOURCE_DIR})

    add_subdirectory (Qt)

  else (CISST_HAS_QT)
    message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires CISST_HAS_QT")
  endif (CISST_HAS_QT)

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)
