# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2003-2012 Johns Hopkins University

project (cisstParameterTypesPython)

cisst_add_pybind11_module (MODULE cisstParameterTypesPython
                           FOLDER cisstParameterTypes
                           SOURCES cisstParameterTypesPybind.cpp ${cisstParameterTypes_CISST_DG_PYTHON_SRCS}
                           MODULE_LINK_LIBRARIES cisstParameterTypes
                                                 cisstMultiTask
                                                 cisstOSAbstraction
                                                 cisstCommon
                           INSTALL_FILES)
