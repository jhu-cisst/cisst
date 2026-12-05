# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# CMakeLists for cisstMesh
#
# Copyright (c) 2020 Johns Hopkins University

project (cisstMeshPython)

cisst_add_swig_module (MODULE cisstMesh
                       INTERFACE_DIRECTORY ..
                       FOLDER cisstMesh
                       HEADER_FILES ../mshPython.h
                       MODULE_LINK_LIBRARIES cisstCommon cisstVector cisstNumerical cisstMesh
                       INSTALL_FILES 1)
