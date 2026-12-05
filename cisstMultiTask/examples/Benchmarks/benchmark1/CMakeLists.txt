# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2026 Johns Hopkins University

# name of project
project(mtsExBenchmark1)

set(REQUIRED_CISST_LIBRARIES cisstCommon cisstOSAbstraction cisstMultiTask cisstParameterTypes)

# find cisst and make sure the required libraries have been compiled
find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES})

if (cisst_FOUND)

  # name the main executable and specifies with source files to use
  add_executable(mtsExBenchmark1
                 clientTask.cpp
                 serverTask.cpp
                 localMain.cpp
                 clientTask.h
                 serverTask.h
                 configuration.h
                 )
  set_property (TARGET mtsExBenchmark1 PROPERTY FOLDER "cisstMultiTask/examples")

  # link with the cisst libraries
  target_link_libraries (mtsExBenchmark1 ${REQUIRED_CISST_LIBRARIES})

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)
