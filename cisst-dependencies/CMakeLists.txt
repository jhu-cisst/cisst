# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2026 Johns Hopkins University

# Support for PkgConfig (used for Graphviz)
find_package (PkgConfig QUIET)
set (CISST_USE_PKG_CONFIG FALSE)
if (PKG_CONFIG_FOUND AND (NOT WIN32 OR MINGW OR DEFINED VCPKG_TARGET_TRIPLET OR DEFINED VCPKG_TOOLCHAIN_FILE OR DEFINED CMAKE_TOOLCHAIN_FILE OR VCPKG_TOOLCHAIN))
  set (CISST_USE_PKG_CONFIG TRUE)
endif ()

# Support for Graphviz
if (CISST_USE_PKG_CONFIG)
  pkg_check_modules (GRAPHVIZ libgvc libcgraph libcdt)

  if (GRAPHVIZ_FOUND)
    # Mark that we have graphviz for the main cisst CMakeLists.txt
    set (GRAPHVIZ_INCLUDE_DIRS ${GRAPHVIZ_INCLUDE_DIRS} PARENT_SCOPE)
    set (GRAPHVIZ_LIBRARY_DIRS ${GRAPHVIZ_LIBRARY_DIRS} PARENT_SCOPE)
    set (GRAPHVIZ_LIBRARIES ${GRAPHVIZ_LIBRARIES} PARENT_SCOPE)
    set (CISST_HAS_GRAPHVIZ ON PARENT_SCOPE)
    set (CISST_HAS_GRAPHVIZ ON)
  else ()
    set (CISST_HAS_GRAPHVIZ OFF PARENT_SCOPE)
    set (CISST_HAS_GRAPHVIZ OFF)
  endif ()
endif (CISST_USE_PKG_CONFIG)

# Support for OpenGL
find_package (OpenGL)
if (OPENGL_FOUND)
  option (CISST_HAS_OPENGL "Is OpenGL available." ON)
  mark_as_advanced (CISST_HAS_OPENGL)
else (OPENGL_FOUND)
  option (CISST_HAS_OPENGL "Is OpenGL available." OFF)
endif (OPENGL_FOUND)

if (CISST_HAS_OPENGL)
  find_package (OpenGL REQUIRED)
endif (CISST_HAS_OPENGL)


# Support for Qt

set (CISST_QT_VERSION "" CACHE STRING "Qt major version to use: empty or AUTO prefers Qt6 then Qt5; otherwise use 6 or 5")
set_property (CACHE CISST_QT_VERSION PROPERTY STRINGS "" AUTO 6 5)

set (CISST_QT_COMPONENTS_COMMON Core Xml Widgets Gui OpenGL)

set (_cisst_qt_versions_to_try)
if (CISST_QT_VERSION STREQUAL "" OR CISST_QT_VERSION STREQUAL "AUTO")
  set (_cisst_qt_versions_to_try 6 5)
elseif (CISST_QT_VERSION STREQUAL "6" OR CISST_QT_VERSION STREQUAL "5")
  set (_cisst_qt_versions_to_try ${CISST_QT_VERSION})
else ()
  message (FATAL_ERROR "CISST_QT_VERSION must be empty, AUTO, 6 or 5")
endif ()

set (CISST_QT_VERSION_FOUND "")
foreach (_cisst_qt_version ${_cisst_qt_versions_to_try})
  if (NOT CISST_QT_VERSION_FOUND)
    set (_cisst_qt_components ${CISST_QT_COMPONENTS_COMMON})
    if (_cisst_qt_version STREQUAL "5")
      list (APPEND _cisst_qt_components XmlPatterns)
    else ()
      list (APPEND _cisst_qt_components OpenGLWidgets)
    endif ()
    find_package (Qt${_cisst_qt_version} QUIET COMPONENTS ${_cisst_qt_components})
    if (Qt${_cisst_qt_version}_FOUND)
      set (CISST_QT_VERSION_FOUND ${_cisst_qt_version})
      message (STATUS "Found Qt${_cisst_qt_version} with required components: ${_cisst_qt_components}")
    else ()
      set (_missing_components)
      foreach (_comp ${_cisst_qt_components})
        if (NOT Qt${_cisst_qt_version}${_comp}_FOUND)
          list (APPEND _missing_components ${_comp})
        endif ()
      endforeach ()
      if (_missing_components)
        message (STATUS "Looking for Qt${_cisst_qt_version}: missing component(s): ${_missing_components}")
      else ()
        message (STATUS "Looking for Qt${_cisst_qt_version}: package Qt${_cisst_qt_version} was not found")
      endif ()
    endif ()
  endif ()
endforeach ()

if (CISST_QT_VERSION_FOUND)
  set (CISST_QT_VERSION ${CISST_QT_VERSION_FOUND} CACHE STRING "Qt major version to use: empty or AUTO prefers Qt6 then Qt5; otherwise use 6 or 5" FORCE)
  option (CISST_HAS_QT "Is Qt available.  If not, Qt widgets and some examples won't be compiled" ON)
else ()
  option (CISST_HAS_QT "Is Qt available.  If not, Qt widgets and some examples won't be compiled" OFF)
endif ()
mark_as_advanced (CISST_HAS_QT)

if (CISST_HAS_QT AND NOT (CISST_QT_VERSION STREQUAL "6" OR CISST_QT_VERSION STREQUAL "5"))
  message (FATAL_ERROR "CISST_HAS_QT is ON but no usable Qt version was found. Set CISST_QT_VERSION to 6 or 5, or turn CISST_HAS_QT OFF.")
endif ()

set (CISST_HAS_QT5 OFF)
set (CISST_HAS_QT6 OFF)
set (CISST_HAS_QT5 OFF PARENT_SCOPE)
set (CISST_HAS_QT6 OFF PARENT_SCOPE)

if (CISST_HAS_QT)
  set (CISST_QT_COMPONENTS ${CISST_QT_COMPONENTS_COMMON})
  if (CISST_QT_VERSION STREQUAL "5")
    list (APPEND CISST_QT_COMPONENTS XmlPatterns)
  else ()
    list (APPEND CISST_QT_COMPONENTS OpenGLWidgets)
  endif ()
  find_package (Qt${CISST_QT_VERSION} REQUIRED COMPONENTS ${CISST_QT_COMPONENTS})
  set (CISST_QT_LIBRARIES)
  foreach (component ${CISST_QT_COMPONENTS})
    list (APPEND CISST_QT_LIBRARIES Qt${CISST_QT_VERSION}::${component})
  endforeach ()
  set (_cisst_qt_qmake_variable Qt${CISST_QT_VERSION}_QMAKE_EXECUTABLE)
  if (${_cisst_qt_qmake_variable})
    set (QT_QMAKE_EXECUTABLE ${${_cisst_qt_qmake_variable}})
  elseif (TARGET Qt${CISST_QT_VERSION}::qmake)
    get_target_property (QT_QMAKE_EXECUTABLE Qt${CISST_QT_VERSION}::qmake IMPORTED_LOCATION)
  endif ()
  set (CISST_HAS_QT${CISST_QT_VERSION} ON)
  set (CISST_HAS_QT${CISST_QT_VERSION} ON PARENT_SCOPE)
  set (CISST_HAS_QT ON PARENT_SCOPE)
  set (CISST_QT_VERSION ${CISST_QT_VERSION} PARENT_SCOPE)
  set (CISST_QT_COMPONENTS ${CISST_QT_COMPONENTS} PARENT_SCOPE)
  set (CISST_QT_LIBRARIES ${CISST_QT_LIBRARIES} PARENT_SCOPE)
  set (CISST_QT_PACKAGES)
  foreach (component ${CISST_QT_COMPONENTS})
    set (package Qt${CISST_QT_VERSION}${component})
    list (APPEND CISST_QT_PACKAGES ${package})
  endforeach ()
else ()
  set (CISST_HAS_QT OFF PARENT_SCOPE)
endif ()

if (CISST_HAS_QT)
  message (STATUS "cisst CMake config: Qt support is ENABLED (Qt major version: ${CISST_QT_VERSION}, components: ${CISST_QT_COMPONENTS})")
else ()
  message (STATUS "cisst CMake config: Qt support is DISABLED (CISST_HAS_QT=OFF)")
endif ()

if (CISST_HAS_QT)
  # OpenGL
  set (CISST_HAS_OPENGL ON CACHE BOOL "Is OpenGL available." FORCE)
  mark_as_advanced (CISST_HAS_OPENGL)
  # XML Qt based
  if (CISST_HAS_QT5)
    set (CISST_FOUND_QT_XML ON CACHE BOOL "Is Qt XML available.  CISST_XML_LIB determines which library is actually used." FORCE)
  else ()
    set (CISST_FOUND_QT_XML OFF CACHE BOOL "Is Qt XML available.  CISST_XML_LIB determines which library is actually used." FORCE)
  endif ()
  mark_as_advanced (CISST_FOUND_QT_XML)

  option (CISST_FETCH_EIGENQT "Fetch EigenQt if no installed package is found" ON)

  # Optionally enable the QtNodes component viewer if Graphviz is available
  if (CISST_HAS_GRAPHVIZ)
     set (CISST_HAS_QTNODES_DEFAULT ON)
  else ()
     set (CISST_HAS_QTNODES_DEFAULT OFF)
     message (WARNING "CISST_HAS_QTNODES set to OFF by default since libgraphviz is not found. You can install graphviz with: sudo apt install libgraphviz-dev and then set CISST_HAS_QTNODES back to ON.")
  endif ()
  option (CISST_HAS_QTNODES "Build the QtNodes component viewer." ${CISST_HAS_QTNODES_DEFAULT})
  option (CISST_FETCH_QTNODES "Fetch QtNodes if no installed package is found" ${CISST_HAS_QTNODES_DEFAULT})

else ()
  # XML Qt based
  set (CISST_FOUND_QT_XML OFF CACHE BOOL "Is Qt XML available.  CISST_XML_LIB determines which library is actually used." FORCE)
  mark_as_advanced (CISST_FOUND_QT_XML)
endif ()


# Wrapping with pybind11 for Python
option (CISST_HAS_PYTHON "Build the Python wrappers for cisst with pybind11." OFF)
mark_as_advanced (CISST_HAS_PYTHON)

if (CISST_HAS_PYTHON OR CISST_cisstInteractive)
  # Force to use exceptions
  set (CISST_CMN_THROW_DOES_ABORT OFF CACHE BOOL "cmnThrow uses abort() instead of throw" FORCE)
  set (CISST_CMN_ASSERT_THROWS_EXCEPTION ON CACHE BOOL "CMN_ASSERT throws an exception instead of abort" FORCE)

  # Find Python, NumPy, and pybind11
  set (CISST_PYTHON_VERSION_REQUIRED "" CACHE STRING "Required Python version (if not empty)")
  if (CISST_PYTHON_VERSION_REQUIRED)
    message (STATUS "Looking for Python ${CISST_PYTHON_VERSION_REQUIRED}")
    find_package (Python ${CISST_PYTHON_VERSION_REQUIRED} EXACT REQUIRED COMPONENTS Interpreter Development NumPy)
  else ()
    find_package (Python REQUIRED COMPONENTS Interpreter Development NumPy)
  endif ()
  if (CISST_HAS_PYTHON)
    find_package (pybind11 REQUIRED)
  endif ()

  set (Python_EXECUTABLE ${Python_EXECUTABLE} PARENT_SCOPE)
  set (PYTHON_ALL_INCLUDE_DIRS ${Python_INCLUDE_DIRS} ${Python_NumPy_INCLUDE_DIRS})
  set (PYTHON_ALL_LIBRARIES ${Python_LIBRARIES})
  set (PYTHON_ALL_INCLUDE_DIRS ${PYTHON_ALL_INCLUDE_DIRS} PARENT_SCOPE)
  set (PYTHON_ALL_LIBRARIES ${PYTHON_ALL_LIBRARIES} PARENT_SCOPE)
endif (CISST_HAS_PYTHON OR CISST_cisstInteractive)


# Support for cisstCommonXML, just to see what is available
find_package (LibXml2)
if (LIBXML2_FOUND)
  set (CISST_FOUND_LIBXML2_XML ON CACHE BOOL "Is LibXml2 XML available.  CISST_XML_LIB determines which library is actually used." FORCE)
  mark_as_advanced (CISST_FOUND_LIBXML2_XML)
else (LIBXML2_FOUND)
  set (CISST_FOUND_LIBXML2_XML OFF CACHE BOOL "Is LibXml2 XML available.  CISST_XML_LIB determines which library is actually used." FORCE)
  mark_as_advanced (CISST_FOUND_LIBXML2_XML)
endif (LIBXML2_FOUND)

# Required support for Orocos-KDL
find_package (orocos_kdl REQUIRED)
set (CISST_HAS_KDL ON PARENT_SCOPE)
