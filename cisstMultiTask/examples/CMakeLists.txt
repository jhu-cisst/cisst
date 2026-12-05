# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2026 Johns Hopkins University

add_subdirectory (tutorial)
add_subdirectory (PeriodicTask)
add_subdirectory (CommandsAndEvents)
if (${CISST_cisstParameterTypes} STREQUAL ON)
  add_subdirectory (Benchmarks)
  if (CISST_HAS_QT)
    add_subdirectory (2DPlotVisualizer)
  endif ()
endif ()
