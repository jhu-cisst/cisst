# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2009-2026 Johns Hopkins University

find_package (cisst COMPONENTS cisstCommon)

if (cisst_FOUND)

  # create data type using the data generator
  cisst_data_generator (cmnExDataGenerator
                        ${CMAKE_CURRENT_BINARY_DIR}
                        ""
                        demoData.cdg)

  # to compile cisst generated code, need to find header file
  include_directories (${CMAKE_CURRENT_BINARY_DIR})

  add_executable (cmnExDataGenerator
                  ${cmnExDataGenerator_CISST_DG_SRCS}
                  main.cpp)
  set_property (TARGET cmnExDataGenerator PROPERTY FOLDER "cisstCommon/examples")
  target_link_libraries (cmnExDataGenerator cisstCommon)
else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires cisstCommon")
endif (cisst_FOUND)
