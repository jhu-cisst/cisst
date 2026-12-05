# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2003-2026 Johns Hopkins University

project (cisstCommonQt)

# to include Qt generated files
include_directories (${CMAKE_CURRENT_BINARY_DIR})

set (CMAKE_AUTOMOC ON)

# add the Qt library
cisst_add_library (
  LIBRARY cisstCommonQt
  LIBRARY_DIR cisstCommon
  FOLDER cisstCommon
  DEPENDENCIES cisstCommon
  SOURCE_FILES cmnClassServicesQt.cpp
               cmnLoggerQtWidget.cpp
               cmnQt.cpp
               cmnQtFontZoom.cpp
  HEADER_FILES cmnExportQt.h
               cmnLoggerQtWidget.h
               cmnQt.h)

target_link_libraries (cisstCommonQt PUBLIC ${CISST_QT_LIBRARIES})
