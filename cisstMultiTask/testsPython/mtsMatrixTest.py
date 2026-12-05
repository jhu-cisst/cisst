# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author: Anton Deguet
# Date: 2010-01-20
#
# Copyright (c) 2010-2026 Johns Hopkins University

import unittest
import numpy

import cisstCommonPython
import cisstVectorPython
import cisstMultiTaskPython

class MatrixTest(unittest.TestCase):
    def setUp(self):
        """Call before every test case."""

    def tearDown(self):
        """Call after every test case."""
        
    def TestType(self):
        """Test mtsIntMat"""
        variable = cisstMultiTaskPython.mtsIntMat(3, 4)
        # check type
        self.assertTrue(isinstance(variable, cisstMultiTaskPython.mtsIntMat))
        self.assertTrue(isinstance(variable, cisstMultiTaskPython.mtsGenericObject))
        self.assertTrue(isinstance(variable, cisstCommonPython.cmnGenericObject))

    def TestDefaultConstructor(self):
        """Test default constructor"""
        variable = cisstMultiTaskPython.mtsDoubleMat()
        self.assertTrue(isinstance(variable, cisstMultiTaskPython.mtsDoubleMat))
        data = variable.Data()
        # this is an array
        self.assertTrue(isinstance(data, numpy.ndarray))
        # dimension is 2
        self.assertTrue(numpy.ndim(data) == 2)
        # size is 0 by default
        self.assertTrue(data.size == 0)

    def TestSizeConstructor(self):
        """Test constructor with size"""
        variable = cisstMultiTaskPython.mtsDoubleMat(10, 5)
        self.assertTrue(isinstance(variable, cisstMultiTaskPython.mtsDoubleMat))
        data = variable.Data()
        # this is an array
        self.assertTrue(isinstance(data, numpy.ndarray))
        # dimension is 2
        self.assertTrue(numpy.ndim(data) == 2)
        # size is 10 * 5 based on constructor parameter
        self.assertTrue(data.size == 10 * 5)
        self.assertTrue(data.shape == (10, 5))
        # make sure content is zeros
        zeroMatrix = numpy.zeros((10, 5), numpy.float64)
        allEqual = (zeroMatrix == data).all()
        self.assertTrue(allEqual)
        
    def TestModify(self):
        """Test data modification"""
        variable = cisstMultiTaskPython.mtsDoubleMat(3, 7)
        # data is a reference so modifying it should
        data = variable.Data()
        data.fill(5.0)
        data2 = variable.Data()
        # these are two different objects (Python)
        self.assertTrue(data is not data2)
        # but they should be equal
        allEqual = (data2 == data).all()
        self.assertTrue(allEqual)
        # always!
        data2[2, 2] = 10.0
        allEqual = (data2 == data).all()
        self.assertTrue(allEqual)
        
