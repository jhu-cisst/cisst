# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2003-2012 Johns Hopkins University

project (cisstVectorPython)

cisst_add_swig_module (MODULE cisstVector
                       INTERFACE_DIRECTORY ..
                       FOLDER cisstVector
                       HEADER_FILES ../vctPython.h
                       MODULE_LINK_LIBRARIES cisstCommon cisstVector
                       INSTALL_FILES 1)
