# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2010-2026 Johns Hopkins University

# this application is needed for cisst and is always compiled along
# the cisst libraries.  It shouldn't use the usual find_package (cisst ...)
set (REQUIRED_CISST_LIBRARIES
     cisstCommon)

include_directories (${CMAKE_CURRENT_SOURCE_DIR})

# we intentionally don't link against cisstCommon to make sure we are
# not hunting for a dll or shared library during the build process.
# Instead we explicitely include the symbols we need.

set (SOURCE_FILES_FROM_cisstCommon
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnClassRegister.cpp
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnClassServicesBase.cpp
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnCommandLineOptions.cpp
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnDataFormat.cpp
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnDataFunctions.cpp
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnDataFunctionsString.cpp
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnGenericObject.cpp
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnLog.cpp
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnSearchPath.cpp
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnTokenizer.cpp
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnClassServices.cpp
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnSerializer.cpp
     ${cisstCommonLibs_SOURCE_DIR}/code/cmnDeSerializer.cpp
     )

# make sure no cisst symbols is considered "imported" by declspec
if (WIN32)
  remove_definitions (-DCISST_DLL)
endif (WIN32)

# name the main executable and specifies with source files to use
add_executable (cisstDataGenerator
                cisstDataGenerator.cpp
                cdgField.h
                cdgField.cpp
                cdgScope.h
                cdgScope.cpp
                cdgGlobal.h
                cdgGlobal.cpp
                cdgClass.h
                cdgClass.cpp
                cdgBaseClass.h
                cdgBaseClass.cpp
                cdgMember.h
                cdgMember.cpp
                cdgEnum.h
                cdgEnum.cpp
                cdgEnumValue.h
                cdgEnumValue.cpp
                cdgTypedef.h
                cdgTypedef.cpp
                cdgInline.h
                cdgInline.cpp
                cdgFile.h
                cdgFile.cpp
                ${SOURCE_FILES_FROM_cisstCommon}
                )
target_compile_features(cisstDataGenerator PUBLIC c_std_99 cxx_std_17)
target_compile_definitions(cisstDataGenerator PRIVATE CISST_DATA_GENERATOR_BUILD)
target_link_libraries (cisstDataGenerator PRIVATE JsonCpp::JsonCpp spdlog::spdlog)
add_executable (cisst::cisstDataGenerator ALIAS cisstDataGenerator)

add_dependencies (cisstDataGenerator cisstRevision cisstBuildType)

set_property (TARGET cisstDataGenerator PROPERTY FOLDER "cisstCommon/applications")

install (TARGETS cisstDataGenerator
         EXPORT cisst-cisstDataGenerator-targets
         COMPONENT cisstCommon
         RUNTIME DESTINATION bin)
set_property (GLOBAL APPEND PROPERTY _CISST_EXPORTED_TARGETS cisstDataGenerator)

  
