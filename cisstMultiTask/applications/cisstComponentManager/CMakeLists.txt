# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2011-2026 Johns Hopkins University

# name of project and executable
project (cisstComponentManager VERSION ${cisst_VERSION})

cmake_minimum_required (VERSION 3.16)

# create a list of libraries needed for this project
set (REQUIRED_CISST_LIBRARIES cisstCommon cisstOSAbstraction cisstMultiTask)

# find cisst and make sure the required libraries have been compiled
find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES} QUIET)

if (cisst_FOUND)

  include_directories (${CMAKE_CURRENT_SOURCE_DIR})

  # name the main executable and specifies with source files to use
  add_executable (cisstComponentManager main.cpp)
  set_property (TARGET cisstComponentManager PROPERTY FOLDER "cisstMultiTask/applications")

  # link with the cisst libraries
  target_link_libraries (cisstComponentManager ${REQUIRED_CISST_LIBRARIES})

  install (TARGETS cisstComponentManager
           COMPONENT cisstMultiTask
           RUNTIME DESTINATION bin)

else (cisst_FOUND)
  cisst_information_message_missing_libraries (${REQUIRED_CISST_LIBRARIES})
endif (cisst_FOUND)
