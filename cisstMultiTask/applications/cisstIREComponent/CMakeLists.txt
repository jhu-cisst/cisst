# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2011-2026 Johns Hopkins University

# name of project and executable
project (cisstIREComponent)

# cisst libraries used for this project
set (REQUIRED_CISST_LIBRARIES cisstCommon cisstOSAbstraction
                              cisstMultiTask cisstInteractive)

# find cisst and make sure the required libraries have been compiled
find_package (cisst COMPONENTS ${REQUIRED_CISST_LIBRARIES} QUIET)

if (cisst_FOUND)

  # name the main executable and specifies with source files to use
  add_executable (cisstIREComponent main.cpp)
  set_property (TARGET cisstIREComponent PROPERTY FOLDER "cisstMultiTask/applications")

  # link with the cisst libraries
  target_link_libraries (cisstIREComponent ${REQUIRED_CISST_LIBRARIES})

  install (TARGETS cisstIREComponent
           COMPONENT cisstMultiTask
           RUNTIME DESTINATION bin)

else (cisst_FOUND)
  cisst_information_message_missing_libraries (${REQUIRED_CISST_LIBRARIES})
endif (cisst_FOUND)
