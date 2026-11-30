#
# (C) Copyright 2003-2026 Johns Hopkins University (JHU), All Rights Reserved.
#
# --- begin cisst license - do not edit ---
#
# This software is provided "as is" under an open source license, with
# no warranty.  The complete license can be found in license.txt and
# http://www.cisst.org/cisst/license.txt.
#
# --- end cisst license ---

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
