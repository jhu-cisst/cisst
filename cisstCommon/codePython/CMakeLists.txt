# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2003-2012 Johns Hopkins University

project (cisstCommonPython)

# create wrappers using swig
cisst_add_swig_module (MODULE cisstCommon
                       INTERFACE_DIRECTORY ..
                       FOLDER cisstCommon
                       HEADER_FILES ../cmnPython.h
                       MODULE_LINK_LIBRARIES cisstCommon
                       INSTALL_FILES 1)
