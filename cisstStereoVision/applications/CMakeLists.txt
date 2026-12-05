# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2014 Johns Hopkins University

# All cisstStereoVision applications
project (cisstStereoVisionApplications)

# Build applications if needed
cisst_offer_application (cisstStereoVision CameraViewer ON)
cisst_offer_application (cisstStereoVision VideoPlayer ON)
cisst_offer_application (cisstStereoVision VideoConverter ON)
