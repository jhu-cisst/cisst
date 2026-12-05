# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2016 Johns Hopkins University

# All cisstRobot libraries
project (cisstRobotLibs)

add_subdirectory (code)

# SWIG Python wrappers
cisst_offer_python (cisstRobot)

# build tests, add an option to skip them (applications and examples are offered in root CMakeLists.txt)
cisst_offer_tests (cisstRobot)
