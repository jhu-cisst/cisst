# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# CMakeLists for cisstOSAbstraction tests
#
# Copyright (c) 2006-2026 Johns Hopkins University

# all source files
set (SOURCE_FILES
     osaPipeExecTest.cpp
     osaSocketTest.cpp
     osaThreadSignalTest.cpp
     )

# all header files
set (HEADER_FILES
     osaPipeExecTest.h
     osaSocketTest.h
     osaThreadSignalTest.h
     )

# add executable for C++ tests
add_executable (cisstOSAbstractionTestsPipeExecUtility osaPipeExecUtility.cpp)
set_property (TARGET cisstOSAbstractionTestsPipeExecUtility PROPERTY FOLDER "cisstOSAbstraction/tests")

# to find executables generated, provide internal configuration
add_definitions(-DCMAKE_CFG_INTDIR_WITH_QUOTES="${CMAKE_CFG_INTDIR}")
add_executable (cisstOSAbstractionTests ${SOURCE_FILES} ${HEADER_FILES})
set_property (TARGET cisstOSAbstractionTests PROPERTY FOLDER "cisstOSAbstraction/tests")
target_link_libraries (cisstOSAbstractionTests
  cisstTestsDriver
  cisstCommon
  cisstOSAbstraction
  ${CMAKE_THREAD_LIBS_INIT})
add_dependencies(cisstOSAbstractionTests cisstOSAbstractionTestsPipeExecUtility)

# threads
find_package (Threads REQUIRED)

# to generate a CTest list of tests
cisst_add_test (cisstOSAbstractionTests INSTANCES 2 ITERATIONS 2)

# To find generated executables
set_target_properties (cisstOSAbstractionTests
                       PROPERTIES COMPILE_DEFINITIONS "CISST_BINARY_DIR=\"${cisst_BINARY_DIR}/\"")
