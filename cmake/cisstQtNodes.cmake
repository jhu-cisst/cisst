#
# (C) Copyright 2026 Johns Hopkins University (JHU), All Rights Reserved.
#
# --- begin cisst license - do not edit ---
#
# This software is provided "as is" under an open source license, with
# no warranty.  The complete license can be found in license.txt and
# http://www.cisst.org/cisst/license.txt.
#
# --- end cisst license ---

# A subsequent configure must not import the dependency from its own build,
# including the private install left by the former ExternalProject integration.
set (_cisst_qtnodes_ignore_path "${CMAKE_IGNORE_PATH}")
set (_cisst_qtnodes_own_package_dirs
     "${CISST_QTNODES_BUILD_DIR}"
     "${cisst_BINARY_DIR}/_deps/qtnodes-build"
     "${cisst_BINARY_DIR}/cisstQtNodes/lib/cmake/QtNodes")
if (CISST_QTNODES_BUILD_DIR)
  list (APPEND _cisst_qtnodes_own_package_dirs
        "${CMAKE_INSTALL_PREFIX}/lib/cmake/QtNodes"
        "${CMAKE_INSTALL_PREFIX}/lib64/cmake/QtNodes")
endif ()
foreach (_dir IN LISTS _cisst_qtnodes_own_package_dirs)
  if (_dir)
    list (APPEND CMAKE_IGNORE_PATH "${_dir}")
    if (QtNodes_DIR STREQUAL _dir)
      unset (QtNodes_DIR CACHE)
      unset (QtNodes_DIR)
    endif ()
  endif ()
endforeach ()
set (CISST_QTNODES_DIR_FOR_CONFIG "")
find_package (QtNodes CONFIG QUIET)
set (CMAKE_IGNORE_PATH "${_cisst_qtnodes_ignore_path}")
if (QtNodes_FOUND)
  get_target_property (_cisst_qtnodes_links QtNodes::QtNodes INTERFACE_LINK_LIBRARIES)
  foreach (_qt_version 5 6)
    if (NOT _qt_version STREQUAL CISST_QT_VERSION
        AND "${_cisst_qtnodes_links}" MATCHES "Qt${_qt_version}::")
      message (FATAL_ERROR "QtNodes and cisst must use the same Qt major version")
    endif ()
  endforeach ()
  return ()
elseif (NOT CISST_FETCH_QTNODES)
  message (FATAL_ERROR "Install QtNodes, set QtNodes_DIR, or enable CISST_FETCH_QTNODES to fetch it.")
endif ()

include (FetchContent)
set (FETCHCONTENT_UPDATES_DISCONNECTED_QTNODES ON CACHE BOOL "Skip updates after downloading QtNodes")
set (CISST_QTNODES_GIT_REPOSITORY "https://github.com/jhu-cisst-external/nodeeditor"
     CACHE STRING "Git repository for the QtNodes dependency")
set (CISST_QTNODES_GIT_TAG "39e862fd179cdf67f674d22653a7f5e5fedea30f"
     CACHE STRING "Git revision for the QtNodes dependency")
mark_as_advanced (CISST_QTNODES_GIT_REPOSITORY CISST_QTNODES_GIT_TAG)

FetchContent_Declare (QtNodes
  GIT_REPOSITORY "${CISST_QTNODES_GIT_REPOSITORY}"
  GIT_TAG "${CISST_QTNODES_GIT_TAG}")

# Keep dependency options local, including when the parent enables testing.
function (_cisst_fetch_qtnodes)
  set (CMAKE_CXX_STANDARD 17)
  set (CMAKE_CXX_STANDARD_REQUIRED ON)
  set (CMAKE_CXX_EXTENSIONS OFF)
  set (CMAKE_INSTALL_DEFAULT_COMPONENT_NAME cisstCommon)
  set (BUILD_SHARED_LIBS ${CISST_BUILD_SHARED_LIBS})
  set (BUILD_TESTING OFF)
  set (BUILD_EXAMPLES OFF)
  set (BUILD_DOCS OFF)
  set (QT_NODES_DEVELOPER_DEFAULTS OFF)
  set (QT_DIR "${Qt${CISST_QT_VERSION}_DIR}")
  if (CISST_HAS_QT6)
    set (USE_QT6 ON)
  else ()
    set (USE_QT6 OFF)
  endif ()
  FetchContent_MakeAvailable (QtNodes)
endfunction ()
_cisst_fetch_qtnodes ()
FetchContent_GetProperties (QtNodes)

# Keep Windows DLLs next to the cisst executables, including when cisst is
# itself added to a larger build, and distinguish multi-config artifacts.
set_target_properties (QtNodes PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${cisst_BINARY_DIR}/bin"
  LIBRARY_OUTPUT_DIRECTORY "${cisst_BINARY_DIR}/lib"
  ARCHIVE_OUTPUT_DIRECTORY "${cisst_BINARY_DIR}/lib")
foreach (_config IN LISTS CMAKE_CONFIGURATION_TYPES)
  string (TOUPPER "${_config}" _upper_config)
  set_target_properties (QtNodes PROPERTIES ${_upper_config}_POSTFIX "-${_config}")
endforeach ()

set (CISST_QTNODES_BUILD_DIR "${qtnodes_BINARY_DIR}" CACHE INTERNAL "QtNodes build package directory" FORCE)
set (CISST_QTNODES_DIR_FOR_CONFIG "${qtnodes_BINARY_DIR}")
message (STATUS "QtNodes added with FetchContent from ${CISST_QTNODES_GIT_REPOSITORY} (${CISST_QTNODES_GIT_TAG})")
