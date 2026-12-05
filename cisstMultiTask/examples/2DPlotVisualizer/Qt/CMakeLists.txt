# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2012-2026 Johns Hopkins University

# List cisst libraries needed
set (REQUIRED_CISST_LIBRARIES cisstCommon
                              cisstCommonQt
                              cisstVector
                              cisstVectorQt
                              cisstOSAbstraction
                              cisstMultiTask
                              cisstMultiTaskQt
                              cisstParameterTypes)

add_executable (mtsExQt2DPlotVisualizerQt
                ../TestComponent.h
                ../TestComponent.cpp
                main.cpp)
set_property (TARGET mtsExQt2DPlotVisualizerQt PROPERTY FOLDER "cisstMultiTask/examples")
target_link_libraries (mtsExQt2DPlotVisualizerQt ${REQUIRED_CISST_LIBRARIES})
