# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author(s): Andrew LaMora
# Created on: 2004-04-30
#
# Copyright (c) 2004-2025 Johns Hopkins University

#------------------------------------------
# Make sure path to irepy is included
#------------------------------------------
#from pkgutil import extend_path
#__path__ = extend_path(__path__, __name__)
import sys
sys.path.extend(__path__)

#------------------------------------------
# Import the IRE libraries
#------------------------------------------
import ireMain

#------------------------------------------
# Global statements
#------------------------------------------

print('Welcome to the IRE!')
print('Use irepy.launch() to launch the IRE GUI')
#ireMain.launchIrePython()


