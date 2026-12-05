# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2026 Johns Hopkins University

# List of cisst libraries needed
set (CISST_LIBRARIES_NEEDED cisstCommon cisstOSAbstraction cisstMultiTask)

# create a library of components
add_library (mtsExPeriodicTaskComponents
             clockComponent.h
             clockComponent.cpp
             sineTask.h
             sineTask.cpp
             sineTaskWithDelay.cpp
             sineTaskWithDelay.h
             )
set_property (TARGET mtsExPeriodicTaskComponents PROPERTY FOLDER "cisstMultiTask/examples")

# link with the cisst libraries
target_link_libraries (mtsExPeriodicTaskComponents ${CISST_LIBRARIES_NEEDED})
