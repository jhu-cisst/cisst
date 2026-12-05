# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2026 Johns Hopkins University

set (REQUIRED_CISST_LIBRARIES cisstCommon cisstOSAbstraction)
find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES})

if (cisst_FOUND)

  add_executable (osaExSerialPortServer server.cpp)
  set_property (TARGET osaExSerialPortServer PROPERTY FOLDER "cisstOSAbstraction/examples")
  target_link_libraries (osaExSerialPortServer ${REQUIRED_CISST_LIBRARIES})

  add_executable (osaExSerialPortClient client.cpp)
  set_property (TARGET osaExSerialPortClient PROPERTY FOLDER "cisstOSAbstraction/examples")
  target_link_libraries (osaExSerialPortClient ${REQUIRED_CISST_LIBRARIES})

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)
