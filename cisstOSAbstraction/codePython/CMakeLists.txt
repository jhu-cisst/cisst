# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# CMakeLists for cisstOSAbstraction
#
# Copyright (c) 2003-2012 Johns Hopkins University

project (cisstOSAbstractionPython)

cisst_add_swig_module (MODULE cisstOSAbstraction
                       INTERFACE_DIRECTORY ..
                       FOLDER cisstOSAbstraction
                       HEADER_FILES ../osaPython.h
                       MODULE_LINK_LIBRARIES cisstCommon cisstOSAbstraction
                       INSTALL_FILES 1)
