# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2026 Johns Hopkins University

cmake_minimum_required (VERSION 3.16)

# create a list of libraries needed for this project
set (REQUIRED_CISST_LIBRARIES cisstCommon)

# find cisst and make sure the required libraries have been compiled
find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES} QUIET)

if (cisst_FOUND)

  include_directories (${CMAKE_CURRENT_SOURCE_DIR})

  add_executable (cisstComponentGenerator
                  cisstComponentGenerator.cpp
                  ccgComponent.h
                  ccgParser.h
                  ccgComponent.cpp
                  ccgParser.cpp)

  set_property (TARGET cisstComponentGenerator PROPERTY FOLDER "cisstMultiTask/applications")

  target_link_libraries (cisstComponentGenerator ${REQUIRED_CISST_LIBRARIES})

  install (TARGETS cisstComponentGenerator
           COMPONENT cisstMultiTask
           RUNTIME DESTINATION bin)

else (cisst_FOUND)
  cisst_information_message_missing_libraries (${REQUIRED_CISST_LIBRARIES})
endif (cisst_FOUND)
