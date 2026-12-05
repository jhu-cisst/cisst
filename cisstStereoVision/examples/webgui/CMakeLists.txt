# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2006-2008 Johns Hopkins University

IF(CISST_SVL_HAS_WEBGUI)
    ADD_EXECUTABLE(svlWebGUI webgui.cpp)

    target_link_libraries (svlWebGUI
                           cisstCommon
                           cisstVector
                           cisstMultiTask
                           cisstOSAbstraction
                           cisstStereoVision)
ENDIF(CISST_SVL_HAS_WEBGUI)
