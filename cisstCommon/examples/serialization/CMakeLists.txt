# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2007-2026 Johns Hopkins University

find_package (cisst COMPONENTS cisstCommon)

if (cisst_FOUND)

  add_library (cmnExSerializationClasses STATIC classes.h classes.cpp)
  target_link_libraries (cmnExSerializationClasses PUBLIC cisst::cisstCommon)
  set_property (TARGET cmnExSerializationClasses PROPERTY FOLDER "cisstCommon/examples")

  add_executable (cmnExSerializationWrite write.cpp)
  set_property (TARGET cmnExSerializationWrite PROPERTY FOLDER "cisstCommon/examples")
  target_link_libraries (cmnExSerializationWrite
    cisstCommon
    cmnExSerializationClasses)

  add_executable (cmnExSerializationRead read.cpp)
  set_property (TARGET cmnExSerializationRead PROPERTY FOLDER "cisstCommon/examples")
  target_link_libraries (cmnExSerializationRead
    cisstCommon
    cmnExSerializationClasses)

  add_executable (cmnExSerializationStringStream writeStringStream.cpp)
  set_property (TARGET cmnExSerializationStringStream PROPERTY FOLDER "cisstCommon/examples")
  target_link_libraries (cmnExSerializationStringStream
    cisstCommon
    cmnExSerializationClasses)

else (cisst_FOUND)
  message ("Information: code in ${CMAKE_CURRENT_SOURCE_DIR} will not be compiled, it requires cisstCommon")
endif (cisst_FOUND)
