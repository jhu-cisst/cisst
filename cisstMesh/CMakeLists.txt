# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2020 Johns Hopkins University

# All cisstMesh libraries
project (cisstMeshLibs)

set (CMAKE_CXX_STANDARD 14)
set (CMAKE_CXX_STANDARD_REQUIRED ON)
set (CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory (code)

cisst_offer_python (cisstMesh)
cisst_offer_tests (cisstMesh)
