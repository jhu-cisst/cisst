# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2003-2012 Johns Hopkins University

project (cisstCommonPython)

# create wrappers using pybind11
cisst_add_pybind11_module (MODULE cisstCommonPython
                            FOLDER cisstCommon
                            SOURCES cisstCommonPybind.cpp ${cisstCommon_CISST_DG_PYTHON_SRCS}
                            MODULE_LINK_LIBRARIES cisstCommon
                            INSTALL_FILES)
