# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# CMakeLists for cisstParameterTypes Tests
#
# Copyright (c) 2003-2026 Johns Hopkins University

# all source files
set (SOURCE_FILES
     prmEventButtonTest.cpp
     prmPositionCartesianGetTest.cpp
     prmPositionJointGetTest.cpp
     prmVelocityCartesianGetTest.cpp
     prmVelocityJointGetTest.cpp
     prmForceCartesianGetTest.cpp
     prmOperatingStateTest.cpp
     )

# all header files
set (HEADER_FILES
     prmSetAndTestGenericObjectSerialization.h
     prmTestGenericObjectConstructor.h
     prmEventButtonTest.h
     prmPositionCartesianGetTest.h
     prmPositionJointGetTest.h
     prmVelocityCartesianGetTest.h
     prmVelocityJointGetTest.h
     prmForceCartesianGetTest.h
     prmOperatingStateTest.h
     )

# Add executable for C++ tests
add_executable (cisstParameterTypesTests ${SOURCE_FILES} ${HEADER_FILES})
set_property (TARGET cisstParameterTypesTests PROPERTY FOLDER "cisstParameterTypes/tests")
target_link_libraries (cisstParameterTypesTests
  cisstTestsDriver
  cisstParameterTypes
  cisstVector
  cisstCommon
  cisstMultiTask)

# To generate a CTest list of tests
cisst_add_test (cisstParameterTypesTests ITERATIONS 1 INSTANCES 1)
