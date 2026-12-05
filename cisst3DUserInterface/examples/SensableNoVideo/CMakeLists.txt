# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2008-2026 Johns Hopkins University

project (ui3ExSensableNoVideo)

# sawSensablePhantom configuration
include_directories (${sawSensablePhantom_INCLUDE_DIR}
                     ${sawKeyboard_INCLUDE_DIR})
link_directories (${sawSensablePhantom_LIBRARY_DIR}
                  ${sawKeyboard_LIBRARY_DIR})

add_executable (ui3ExSensableNoVideo main.cpp)

target_link_libraries (ui3ExSensableNoVideo
  ui3ExBehaviors
  ${sawSensablePhantom_LIBRARIES}
  ${sawKeyboard_LIBRARIES}
  cisstCommon
  cisstVector
  cisstOSAbstraction
  cisstMultiTask
  cisstStereoVision
  cisstParameterTypes
  cisst3DUserInterface)

