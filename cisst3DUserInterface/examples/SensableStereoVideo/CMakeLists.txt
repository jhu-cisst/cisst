# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2008-2026 Johns Hopkins University

project (cisst3DUserInterfaceSensableStereoVideo)

add_executable (cisst3DUserInterfaceSensableStereoVideo main.cpp)

target_link_libraries (cisst3DUserInterfaceSensableStereoVideo cisst3DUserInterfaceBehaviors)

target_link_libraries (3DUserInterfaceTutorialExample2
                             cisstCommon cisstVector cisstOSAbstraction cisstMultiTask
                             cisstStereoVision cisstParameterTypes cisst3DUserInterface)
