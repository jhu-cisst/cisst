# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2016 Johns Hopkins University

# All cisstRobot libraries
project (cisstRobotLibs)

if (CISST_HAS_KDL)
  add_subdirectory (code)
  target_link_libraries (cisstRobot PUBLIC Eigen3::Eigen orocos-kdl)

  # Python wrappers require the cisstRobot library defined above.
  cisst_offer_python (cisstRobot)
endif (CISST_HAS_KDL)
