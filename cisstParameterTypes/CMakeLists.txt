# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2013 Johns Hopkins University

# All cisstParameterTypes libraries
project (cisstParameterTypesLibs)

add_subdirectory (code)

# Python wrappers
cisst_offer_python (cisstParameterTypes)
cisst_offer_tests_python (cisstParameterTypes)

if (CISST_HAS_QT)
  add_subdirectory (codeQt)
endif (CISST_HAS_QT)

# build tests, add an option to skip them (examples are offered in root CMakeLists.txt)
cisst_offer_tests (cisstParameterTypes)
