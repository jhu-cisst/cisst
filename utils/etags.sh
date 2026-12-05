#!/bin/sh
# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author(s): Anton Deguet
# Created on: 2010-11-29
#
# Copyright (c) 2010-2012 Johns Hopkins University

find . -name "*.h" -o -name "*.cpp" -o -name "*.py" -o -name "*.i" -o -name "*.txt" -o -name "*.in" -o -name "*.sh" -o -name "*.tex" -o -name "*.cmake" -o -name "*.ice" -o -name "*.ui" -o -name "*.java" -o -name "*.dox" -o -name "*.cdg" | xargs etags
