# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2009-2026 Johns Hopkins University

# List cisst libraries needed
set (REQUIRED_CISST_LIBRARIES cisstCommon
                              cisstCommonQt
                              cisstVector
                              cisstVectorQt
                              cisstOSAbstraction
                              cisstMultiTask
                              cisstMultiTaskQt
                              cisstParameterTypes)

find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES})

if (cisst_FOUND)
  add_executable (prmExQt
                  TestComponent.h
                  TestComponent.cpp
                  main.cpp)
  set_property (TARGET prmExQt PROPERTY FOLDER "cisstParameterTypes/examples")
  target_link_libraries (prmExQt ${REQUIRED_CISST_LIBRARIES})

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)
