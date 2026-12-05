# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# CMakeLists for cisstRobotPython
#
# Copyright (c) 2016 Johns Hopkins University

project (cisstRobotPython)

# create wrappers using swig
cisst_add_swig_module (MODULE cisstRobot
                       INTERFACE_DIRECTORY ..
                       FOLDER cisstRobot
                       HEADER_FILES ../robPython.h
                       MODULE_LINK_LIBRARIES cisstRobot cisstNumerical cisstVector cisstCommon
                       INSTALL_FILES 1)
