# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2008-2026 Johns Hopkins University

project (cisst3DUserInterfaceSensableStereoVideoNetwork)

add_executable (cisst3DUserInterfaceSensableStereoVideoNetwork main.cpp)

target_link_libraries (cisst3DUserInterfaceSensableStereoVideoNetwork
  cisst3DUserInterfaceBehaviors
  cisstCommon
  cisstVector
  cisstOSAbstraction
  cisstMultiTask
  cisstStereoVision
  cisstParameterTypes
  cisst3DUserInterface)

