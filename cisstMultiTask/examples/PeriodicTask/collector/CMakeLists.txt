# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2009-2026 Johns Hopkins University

# List cisst libraries needed
set (REQUIRED_CISST_LIBRARIES cisstCommon
                              cisstVector
                              cisstOSAbstraction
                              cisstMultiTask)

add_executable (mtsExPeriodicTaskCollector
                main.cpp)
set_property (TARGET mtsExPeriodicTaskCollector PROPERTY FOLDER "cisstMultiTask/examples")
target_link_libraries (mtsExPeriodicTaskCollector
  mtsExPeriodicTaskComponents
  ${REQUIRED_CISST_LIBRARIES})
