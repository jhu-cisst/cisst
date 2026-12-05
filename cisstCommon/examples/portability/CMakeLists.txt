# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2009-2026 Johns Hopkins University

find_package (cisst COMPONENTS cisstCommon)

if (cisst_FOUND)
  add_executable (cmnExPortability portability.cpp)
  set_property (TARGET cmnExPortability PROPERTY FOLDER "cisstCommon/examples")
  target_link_libraries (cmnExPortability cisstCommon)
else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires cisstCommon")
endif (cisst_FOUND)
