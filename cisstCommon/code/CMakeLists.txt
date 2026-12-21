# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2003-2024 Johns Hopkins University

project (cisstCommon)

# create data type using the data generator
cisst_data_generator (cisstCommon
  "${cisst_BINARY_DIR}/include" # where to save the file
  "cisstCommon/"                # sub directory for include
  ../cmnJointType.cdg
  )

# all source files
set (SOURCE_FILES
     cmnClassRegister.cpp
     cmnClassServicesBase.cpp
     cmnClassServices.cpp
     cmnCommandLineOptions.cpp
     cmnDataFunctions.cpp
     cmnDataFunctionsJSON.cpp
     cmnDataFunctionsString.cpp
     cmnDataFormat.cpp
     cmnDeSerializer.cpp
     cmnGenericObject.cpp
     cmnGetChar.cpp
     cmnKbHit.cpp
     cmnLogLoD.cpp
     cmnLogger.cpp
     cmnObjectRegister.cpp
     cmnOutputMultiplexer.cpp
     cmnPortability.cpp
     cmnSearchPath.cpp
     cmnSerializer.cpp
     cmnStreamRawParser.cpp
     cmnStrings.cpp
     cmnPrintf.cpp
     cmnTokenizer.cpp
     cmnTypeTraits.cpp
     )

# all header files
set (HEADER_FILES
     cmnAccessorMacros.h
     cmnAssert.h
     cmnCallbackStreambuf.h
     cmnClassRegister.h
     cmnClassRegisterMacros.h
     cmnClassServicesBase.h
     cmnClassServices.h
     cmnCommandLineOptions.h
     cmnConstants.h
     cmnDataFunctions.h
     cmnDataFunctionsJSON.h
     cmnDataFunctionsEigenJSON.h
     cmnDataFunctionsEnumMacros.h
     cmnDataFunctionsMacros.h
     cmnDataFunctionsString.h
     cmnDataFunctionsVector.h
     cmnDataFunctionsArray.h
     cmnDataFunctionsList.h
     cmnDataFunctionsPath.h
     cmnDataFunctionsSet.h
     cmnDataFunctionsVectorHelpers.h
     cmnDataFunctionsMatrixHelpers.h
     cmnDataFunctionsEigen.h
     cmnDataFormat.h
     cmnDeSerializer.h
     cmnExport.h
     cmnExportMacros.h
     cmnForwardDeclarations.h
     cmnGenericObject.h
     cmnGetChar.h
     cmnKbHit.h
     cmnLogLoD.h
     cmnLogger.h
     cmnLODMultiplexerStreambuf.h
     cmnLODOutputMultiplexer.h
     cmnMultiplexerStreambuf.h
     cmnMultiplexerStreambufProxy.h
     cmnNamedMap.h
     cmnObjectRegister.h
     cmnOutputMultiplexer.h
     cmnPortability.h
     cmnPrintf.h
     cmnRequiresDeepCopy.h
     cmnSearchPath.h
     cmnSerializer.h
     cmnStreamRawParser.h
     cmnStrings.h
     cmnThrow.h
     cmnTokenizer.h
     cmnTypeTraits.h
     cmnUnits.h
     )

cisst_add_library (
  LIBRARY cisstCommon
  FOLDER cisstCommon
  SOURCE_FILES ${SOURCE_FILES}
  HEADER_FILES ${HEADER_FILES}
  ADDITIONAL_SOURCE_FILES ${cisstCommon_CISST_DG_SRCS}
  ADDITIONAL_HEADER_FILES_RELATIVE ${cisstCommon_CISST_DG_HDRS}
  )

add_dependencies (cisstCommon cisstRevision cisstBuildType cisstDataGenerator)
  
install (
  FILES ${cisstCommon_CISST_DG_HDRS_FULLPATH}
  DESTINATION "include/cisstCommon")

target_link_libraries (cisstCommon PUBLIC Eigen3::Eigen JsonCpp::JsonCpp)

if (CISST_HAS_LINUX_XENOMAI)
  target_include_directories (cisstCommon PUBLIC ${CISST_XENOMAI_INCLUDE_DIRECTORIES})
  target_link_libraries (cisstCommon PUBLIC ${CISST_XENOMAI_LIBRARIES})
endif ()

if (CMAKE_THREAD_LIBS_INIT)
  target_link_libraries (cisstCommon PUBLIC ${CMAKE_THREAD_LIBS_INIT})
endif ()
