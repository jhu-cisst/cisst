# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author(s): Anton Deguet
# Created on: 2009-11-16
#
# Copyright (c) 2009-2026 Johns Hopkins University

set (REQUIRED_CISST_LIBRARIES cisstCommon cisstCommonQt)
find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES})

if (cisst_FOUND)
  add_executable (cmnExLoggerQt main.cpp)
  set_property (TARGET cmnExLoggerQt PROPERTY FOLDER "cisstCommon/examples")
  target_link_libraries (cmnExLoggerQt ${REQUIRED_CISST_LIBRARIES})
else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)
