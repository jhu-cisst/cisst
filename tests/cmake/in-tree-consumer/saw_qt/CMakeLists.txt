# SPDX-License-Identifier: MIT OR LicenseRef-CISST

project (sawQt VERSION 1.5.0)

find_package (cisst 1.5 REQUIRED COMPONENTS cisstCommon)
if (CISST_HAS_QT)
  find_package (cisst 1.5 REQUIRED COMPONENTS cisstCommon cisstMultiTaskQt)
  if (NOT TARGET Qt${CISST_QT_VERSION}::Widgets)
    message (FATAL_ERROR "In-tree Qt SAW component did not discover Qt Widgets")
  endif ()
  add_executable (sawQtApp ../../qt-dependencies/main.cpp)
  target_compile_definitions (sawQtApp PRIVATE TEST_QT)
  target_link_libraries (sawQtApp PRIVATE ${cisst_LIBRARIES})
endif ()
