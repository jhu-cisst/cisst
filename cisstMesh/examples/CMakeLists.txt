# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2020-2026 Johns Hopkins University

set (REQUIRED_CISST_LIBRARIES cisstCommon cisstVector cisstMesh)
find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES})

if (cisst_FOUND)

add_executable (mshExMesh mesh.cpp)
set_property (TARGET mshExMesh PROPERTY FOLDER "cisstMesh/examples")
target_link_libraries (mshExMesh ${cisst_LIBRARIES})

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)
