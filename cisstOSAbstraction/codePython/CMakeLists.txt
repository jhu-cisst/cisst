# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# CMakeLists for cisstOSAbstraction
#
# Copyright (c) 2003-2012 Johns Hopkins University

project (cisstOSAbstractionPython)

cisst_add_pybind11_module (MODULE cisstOSAbstractionPython
                            FOLDER cisstOSAbstraction
                            SOURCES cisstOSAbstractionPybind.cpp
                            MODULE_LINK_LIBRARIES cisstCommon cisstOSAbstraction
                            INSTALL_FILES)
