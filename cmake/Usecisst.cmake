# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author(s): Anton Deguet
# Created on: 2010-08-11
#
# Copyright (c) 2010-2026 Johns Hopkins University

message (DEPRECATION
  "Usecisst.cmake is deprecated. Use find_package(cisst REQUIRED COMPONENTS ...) "
  "and link targets with target_link_libraries(... ${cisst_LIBRARIES}) or cisst:: targets.")
