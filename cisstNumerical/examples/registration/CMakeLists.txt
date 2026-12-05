# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2009-2026 Johns Hopkins University

set (REQUIRED_CISST_LIBRARIES cisstCommon cisstVector cisstNumerical)
find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES})

if (cisst_FOUND)

  if (CISST_HAS_CISSTNETLIB)
    add_executable (nmrExRegistrationAccuracy Accuracy.cpp DataSet.cpp DataSet.h)
    set_property (TARGET nmrExRegistrationAccuracy PROPERTY FOLDER "cisstNumerical/examples")
    target_link_libraries (nmrExRegistrationAccuracy ${REQUIRED_CISST_LIBRARIES})

    add_executable (nmrExRegistrationDistances Distances.cpp DataSet.cpp DataSet.h)
    set_property (TARGET nmrExRegistrationDistances PROPERTY FOLDER "cisstNumerical/examples")
    target_link_libraries (nmrExRegistrationDistances ${REQUIRED_CISST_LIBRARIES})

  else (CISST_HAS_CISSTNETLIB)
    message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires CISST_HAS_CISSTNETLIB")
  endif (CISST_HAS_CISSTNETLIB)

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires ${REQUIRED_CISST_LIBRARIES}")
endif (cisst_FOUND)
