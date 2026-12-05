# SPDX-License-Identifier: MIT OR LicenseRef-CISST

project (sawCore VERSION 1.5.0)

# Mirrors sawKeyboard/components/CMakeLists.txt.
set (REQUIRED_CISST_LIBRARIES
     cisstCommon
     cisstVector
     cisstOSAbstraction
     cisstMultiTask
     cisstParameterTypes)

find_package (cisst 1.5 REQUIRED COMPONENTS ${REQUIRED_CISST_LIBRARIES})
if (TARGET Qt5::Core OR TARGET Qt6::Core)
  message (FATAL_ERROR "In-tree core SAW component unexpectedly discovered Qt")
endif ()

add_library (sawCoreLib core.cpp)
target_link_libraries (sawCoreLib PUBLIC ${cisst_LIBRARIES})
