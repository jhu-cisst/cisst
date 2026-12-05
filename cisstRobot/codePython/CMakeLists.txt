# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# CMakeLists for cisstRobotPython
#
# Copyright (c) 2016 Johns Hopkins University

project (cisstRobotPython)

# create wrappers using pybind11
cisst_add_pybind11_module (MODULE cisstRobotPython
                            FOLDER cisstRobot
                            SOURCES cisstRobotPybind.cpp
                            MODULE_LINK_LIBRARIES cisstRobot cisstCommon
                            INSTALL_FILES)
