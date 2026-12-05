# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# CMakeLists for cisstParameterTypesQt
#
# Copyright (c) 2003-2026 Johns Hopkins University

project (cisstParameterTypesQt)

# to include Qt generated files
include_directories (${CMAKE_CURRENT_BINARY_DIR})

set (CMAKE_AUTOMOC ON)

cisst_add_library (LIBRARY cisstParameterTypesQt
                   LIBRARY_DIR cisstParameterTypes
                   FOLDER cisstParameterTypes
                   DEPENDENCIES cisstCommon
                                cisstOSAbstraction
                                cisstVector
                                cisstVectorQt
                                cisstMultiTask
                                cisstParameterTypes
                   SOURCE_FILES prmEventButtonQtWidget.cpp
                                prmInputDataQtWidget.cpp
                                prmOperatingStateQtWidget.cpp
                                prmForceCartesianGetQtWidget.cpp
                                prmPositionCartesianGetQtWidget.cpp
                                prmPositionCartesianGetQtWidgetFactory.cpp
                                prmPositionCartesianArrayGetQtWidget.cpp
                                prmPositionJointSetQtWidget.cpp
                                prmStateJointQtWidget.cpp
                                prmStateRobotQtWidget.cpp
                   HEADER_FILES prmForwardDeclarationsQt.h
                                prmEventButtonQtWidget.h
                                prmInputDataQtWidget.h
                                prmOperatingStateQtWidget.h
                                prmForceCartesianGetQtWidget.h
                                prmPositionCartesianGetQtWidget.h
                                prmPositionCartesianGetQtWidgetFactory.h
                                prmPositionCartesianArrayGetQtWidget.h
                                prmPositionJointSetQtWidget.h
                                prmStateJointQtWidget.h
                                prmStateRobotQtWidget.h
                                prmExportQt.h)

target_link_libraries (cisstParameterTypesQt PUBLIC ${CISST_QT_LIBRARIES})
