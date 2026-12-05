# SPDX-License-Identifier: MIT OR LicenseRef-CISST

project (sawTests VERSION 1.5.0)

# Mirrors sawRobotIO1394/core/tests/CMakeLists.txt.
find_package (cisst 1.5 REQUIRED COMPONENTS cisstCommon)
if (CISST_cisstTestsDriver)
  find_package (cisst 1.5 REQUIRED COMPONENTS cisstCommon cisstTestsDriver)
  if (NOT TARGET CppUnit::CppUnit)
    message (FATAL_ERROR "In-tree test SAW component did not discover CppUnit::CppUnit")
  endif ()
  if (NOT CPPUNIT_FOUND OR NOT CPPUNIT_LIBRARIES OR NOT CPPUNIT_INCLUDE_DIR)
    message (FATAL_ERROR "In-tree test SAW component missing legacy CppUnit variables (FOUND=${CPPUNIT_FOUND}, LIBS=${CPPUNIT_LIBRARIES}, INC=${CPPUNIT_INCLUDE_DIR})")
  endif ()
  include_directories (${CPPUNIT_INCLUDE_DIR})
  add_executable (sawTestsApp ../../qt-dependencies/test_driver.cpp)
  target_link_libraries (sawTestsApp PRIVATE ${cisst_LIBRARIES})
endif ()
