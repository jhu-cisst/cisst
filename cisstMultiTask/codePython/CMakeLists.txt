# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# CMakeLists for cisstMultiTask Python wrapping
#
# Copyright (c) 2003-2025 Johns Hopkins University

project (cisstMultiTaskPython)

if (WIN32)
  # For conditional compilation on Windows
  set_property (SOURCE "../cisstMultiTask.i" PROPERTY COMPILE_DEFINITIONS SWIG_WINDOWS)
endif ()

# create wrappers using swig
cisst_add_swig_module (MODULE cisstMultiTask
                       INTERFACE_DIRECTORY ..
                       FOLDER cisstMultiTask
                       HEADER_FILES ../mtsPython.h
                       MODULE_LINK_LIBRARIES cisstMultiTask cisstOSAbstraction cisstVector cisstCommon
                       INSTALL_FILES 1)

if (WIN32 AND CMAKE_CL_64)
    message("cisstMultiTaskPython: added /bigobj flag")
    set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /bigobj")
endif (WIN32 AND CMAKE_CL_64)
