# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# CMakeLists for cisstMesh tests
#
# Copyright (c) 2006-2026 Johns Hopkins University

# all source files
set (SOURCE_FILES
  mshAlgPDTreeCPMeshTest.cpp
  )

# all header files
set (HEADER_FILES
  mshAlgPDTreeCPMeshTest.h
  )

add_executable (cisstMeshTests ${SOURCE_FILES} ${HEADER_FILES})
set_property (TARGET cisstMeshTests PROPERTY FOLDER "cisstMesh/tests")
target_link_libraries (cisstMeshTests
  cisstTestsDriver
  cisstCommon
  cisstMesh)

# to generate a CTest list of tests
cisst_add_test (cisstMeshTests INSTANCES 2 ITERATIONS 2)

# To find generated executables
set_target_properties (cisstMeshTests
                       PROPERTIES COMPILE_DEFINITIONS "CISST_BINARY_DIR=\"${cisst_BINARY_DIR}/\"")
