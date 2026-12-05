# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2026 Johns Hopkins University

if (CISST_HAS_QT)
  add_subdirectory (Qt)
else (CISST_HAS_QT)
  message("Information: code in ${CMAKE_CURRENT_SOURCE_DIR}/Qt will not be compiled, it requires CISST_HAS_QT")
endif (CISST_HAS_QT)
