# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2003-2026 Johns Hopkins University

if( CISST_cisstNumerical AND CISST_HAS_CISSTNETLIB )

  # all source files
  set (SOURCE_FILES
       robDHTest.cpp
       robManipulatorTest.cpp
  #     robMassTest.cpp
       robRobotsKinematics.cpp
       )

  # all header files
  set (HEADER_FILES
       robDHTest.h
       robManipulatorTest.h
  #     robMassTest.h
       robRobotsKinematics.h
       )

  # Add executable for C++ tests
  add_executable (cisstRobotTests ${SOURCE_FILES} ${HEADER_FILES})
  set_property (TARGET cisstRobotTests PROPERTY FOLDER "cisstRobot/tests")
  target_link_libraries (cisstRobotTests
    cisstTestsDriver
    cisstCommon
    cisstVector
    cisstOSAbstraction
    cisstRobot)

  # To generate a CTest list of tests
  cisst_add_test (cisstRobotTests ITERATIONS 10 INSTANCES 2)

endif( CISST_cisstNumerical AND CISST_HAS_CISSTNETLIB )
