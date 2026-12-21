# initial CMake cache values for travis.ci builds

# Compile for shared libraries
set (CISST_BUILD_SHARED_LIBS ON CACHE BOOL "")

# Force compilation for optional libraries
set (CISST_cisstRobot ON CACHE BOOL "")

# XML parsing
set (CISST_cisstCommonXML OFF CACHE BOOL "")

# Unit tests
set (CISST_BUILD_TESTS ON CACHE BOOL "")

# Build examples
set (CISST_BUILD_EXAMPLES OFF CACHE BOOL "")

# Qt
set (CISST_HAS_QT6 ON CACHE BOOL "")

# KDL
set (CISST_HAS_KDL ON CACHE BOOL "")
