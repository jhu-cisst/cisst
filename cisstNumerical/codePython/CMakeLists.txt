# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# CMakeLists for cisstNumerical
#
# Copyright (c) 2003-2012 Johns Hopkins University

project (cisstNumericalPython)

cisst_add_swig_module (MODULE cisstNumerical
                       INTERFACE_DIRECTORY ..
                       FOLDER cisstNumerical
                       HEADER_FILES ../nmrPython.h
                       MODULE_LINK_LIBRARIES cisstCommon cisstVector cisstNumerical
                       INSTALL_FILES 1)
