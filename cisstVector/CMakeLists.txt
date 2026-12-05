# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2012 Johns Hopkins University

# All cisstVector libraries
project (cisstVectorLibs)

add_subdirectory (code)

cisst_offer_python (cisstVector)
cisst_offer_tests_python (cisstVector)

if (CISST_HAS_QT AND CISST_HAS_OPENGL)
  add_subdirectory (codeQt)
endif (CISST_HAS_QT AND CISST_HAS_OPENGL)

# build tests, add an option to skip them (examples are offered in root CMakeLists.txt)
cisst_offer_tests (cisstVector)
