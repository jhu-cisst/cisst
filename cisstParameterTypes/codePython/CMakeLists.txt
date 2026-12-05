# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2003-2012 Johns Hopkins University

project (cisstParameterTypesPython)

cisst_add_swig_module (MODULE cisstParameterTypes
                       INTERFACE_DIRECTORY ..
                       FOLDER cisstParameterTypes
                       HEADER_FILES ../prmPython.h
                       MODULE_LINK_LIBRARIES cisstParameterTypes
                                             cisstMultiTask
                                             cisstOSAbstraction
                                             cisstVector
                                             cisstCommon
                       INSTALL_FILES 1)
