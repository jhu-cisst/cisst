# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author(s): Daniel Li, Anton Deguet
# Created on: 2009-05-20
#
# Copyright (c) 2009-2010 Johns Hopkins University

import numpy

# import all test classes
from cisstVectorPythonTestPython import vctDynamicVectorTypemapsTest_char
from cisstVectorPythonTestPython import vctDynamicVectorTypemapsTest_unsigned_char
from cisstVectorPythonTestPython import vctDynamicVectorTypemapsTest_short
from cisstVectorPythonTestPython import vctDynamicVectorTypemapsTest_unsigned_short
from cisstVectorPythonTestPython import vctDynamicVectorTypemapsTest_int
from cisstVectorPythonTestPython import vctDynamicVectorTypemapsTest_unsigned_int
from cisstVectorPythonTestPython import vctDynamicVectorTypemapsTest_double

from cisstVectorPythonTestPython import vctFixedSizeVectorTypemapsTest_int_4
from cisstVectorPythonTestPython import vctFixedSizeVectorTypemapsTest_uint_4
from cisstVectorPythonTestPython import vctFixedSizeVectorTypemapsTest_double_4

from cisstVectorPythonTestPython import vctDynamicMatrixTypemapsTest_char
from cisstVectorPythonTestPython import vctDynamicMatrixTypemapsTest_unsigned_char
from cisstVectorPythonTestPython import vctDynamicMatrixTypemapsTest_short
from cisstVectorPythonTestPython import vctDynamicMatrixTypemapsTest_unsigned_short
from cisstVectorPythonTestPython import vctDynamicMatrixTypemapsTest_int
from cisstVectorPythonTestPython import vctDynamicMatrixTypemapsTest_unsigned_int
from cisstVectorPythonTestPython import vctDynamicMatrixTypemapsTest_double

from cisstVectorPythonTestPython import vctFixedSizeMatrixTypemapsTest_int_4_4
from cisstVectorPythonTestPython import vctFixedSizeMatrixTypemapsTest_uint_4_4
from cisstVectorPythonTestPython import vctFixedSizeMatrixTypemapsTest_double_4_4

from cisstVectorPythonTestPython import vctDynamicNArrayTypemapsTest_char_4
from cisstVectorPythonTestPython import vctDynamicNArrayTypemapsTest_unsigned_char_4
from cisstVectorPythonTestPython import vctDynamicNArrayTypemapsTest_short_4
from cisstVectorPythonTestPython import vctDynamicNArrayTypemapsTest_unsigned_short_4
from cisstVectorPythonTestPython import vctDynamicNArrayTypemapsTest_int_4
from cisstVectorPythonTestPython import vctDynamicNArrayTypemapsTest_unsigned_int_4
from cisstVectorPythonTestPython import vctDynamicNArrayTypemapsTest_double_4


# define which types to use and their numpy/C++ test classes correspondences
vctDynamicVectorTypemapsTest_types = {# numpy.int8  : vctDynamicVectorTypemapsTest_char, // SWIG creates this int8 as char
                                      numpy.uint8  : vctDynamicVectorTypemapsTest_unsigned_char,
                                      numpy.int16  : vctDynamicVectorTypemapsTest_short,
                                      numpy.uint16  : vctDynamicVectorTypemapsTest_unsigned_short,
                                      numpy.int32  : vctDynamicVectorTypemapsTest_int,
                                      numpy.uint32  : vctDynamicVectorTypemapsTest_unsigned_int,
                                      numpy.double : vctDynamicVectorTypemapsTest_double}

vctFixedSizeVectorTypemapsTest_types = {numpy.int32  : vctFixedSizeVectorTypemapsTest_int_4,
                                        numpy.uint32 : vctFixedSizeVectorTypemapsTest_uint_4,
                                        numpy.double : vctFixedSizeVectorTypemapsTest_double_4}

vctDynamicMatrixTypemapsTest_types = {# numpy.int8  : vctDynamicMatrixTypemapsTest_char,
                                      numpy.uint8  : vctDynamicMatrixTypemapsTest_unsigned_char,
                                      numpy.int16  : vctDynamicMatrixTypemapsTest_short,
                                      numpy.uint16  : vctDynamicMatrixTypemapsTest_unsigned_short,
                                      numpy.int32  : vctDynamicMatrixTypemapsTest_int,
                                      numpy.uint32  : vctDynamicMatrixTypemapsTest_unsigned_int,
                                      numpy.double : vctDynamicMatrixTypemapsTest_double}

vctFixedSizeMatrixTypemapsTest_types = {numpy.int32  : vctFixedSizeMatrixTypemapsTest_int_4_4,
                                        numpy.uint32 : vctFixedSizeMatrixTypemapsTest_uint_4_4,
                                        numpy.double : vctFixedSizeMatrixTypemapsTest_double_4_4}

vctDynamicNArrayTypemapsTest_types = {# numpy.int8  : vctDynamicNArrayTypemapsTest_char_4,
                                      numpy.uint8  : vctDynamicNArrayTypemapsTest_unsigned_char_4,
                                      numpy.int16  : vctDynamicNArrayTypemapsTest_short_4,
                                      numpy.uint16  : vctDynamicNArrayTypemapsTest_unsigned_short_4,
                                      numpy.int32  : vctDynamicNArrayTypemapsTest_int_4,
                                      numpy.uint32  : vctDynamicNArrayTypemapsTest_unsigned_int_4,
                                      numpy.double : vctDynamicNArrayTypemapsTest_double_4}
