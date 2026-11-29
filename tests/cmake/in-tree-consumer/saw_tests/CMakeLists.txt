project (sawTests VERSION 1.5.0)

# Mirrors sawRobotIO1394/core/tests/CMakeLists.txt.
find_package (cisst 1.5 REQUIRED COMPONENTS cisstCommon)
if (CISST_cisstTestsDriver)
  find_package (cisst 1.5 REQUIRED COMPONENTS cisstCommon cisstTestsDriver)
  if (NOT TARGET CppUnit::CppUnit)
    message (FATAL_ERROR "In-tree test SAW component did not discover CppUnit::CppUnit")
  endif ()
  add_executable (sawTestsApp ../../qt-dependencies/test_driver.cpp)
  target_link_libraries (sawTestsApp PRIVATE ${cisst_LIBRARIES})
endif ()
