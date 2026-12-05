# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2012 Johns Hopkins University

# All cisstStereoVision libraries
project (cisstStereoVisionLibs)

add_subdirectory (code)

cisst_offer_python (cisstStereoVision)

if (CISST_HAS_QT)
  add_subdirectory (codeQt)
endif (CISST_HAS_QT)
