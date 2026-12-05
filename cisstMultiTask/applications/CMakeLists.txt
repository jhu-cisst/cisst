# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2026 Johns Hopkins University

# All cisstMultiTask applications
project (cisstMultiTaskApplications)

# Build applications if needed
cisst_offer_application (cisstMultiTask ComponentGenerator OFF)
cisst_offer_application (cisstMultiTask ComponentManager ON)

# Python dependent applications
if (CISST_HAS_SWIG_PYTHON)
  cisst_offer_application (cisstMultiTask IREComponent ON)
else (CISST_HAS_SWIG_PYTHON)
  cisst_do_not_offer_application (cisstMultiTask IREComponent)
endif (CISST_HAS_SWIG_PYTHON)
