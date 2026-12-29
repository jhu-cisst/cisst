# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author: Anton Deguet
# Date: 2010-01-20
#
# Copyright (c) 2010-2026 Johns Hopkins University

import unittest

import cisstCommonPython
import cisstMultiTaskPython

class GenericObjectProxyTest(unittest.TestCase):
    def Test_mtsStdDouble3Proxy(self):
        values = [0.3, 700.0, 0.5]
        variable = cisstMultiTaskPython.mtsStdDouble3Proxy(values)
        self.assertEqual(list(variable.Data), values)
        variable.Data = [0.1, 1200.0, 0.2]
        self.assertEqual(list(variable.GetDataCopy()), [0.1, 1200.0, 0.2])

    def setUp(self):
        """Call before every test case."""

    def tearDown(self):
        """Call after every test case."""
        
    def Test_mtsInt(self):
        """Test mtsInt"""
        variable = cisstMultiTaskPython.mtsInt(4)
        # check type
        self.assertTrue(isinstance(variable, cisstMultiTaskPython.mtsInt))
        self.assertTrue(isinstance(variable, cisstMultiTaskPython.mtsGenericObject))
        self.assertTrue(isinstance(variable, cisstCommonPython.cmnRegisteredObject))
        # check default value and modify
        self.assertTrue(variable.Data == 4)
        variable.Data = 8
        self.assertTrue(variable.Data == 8)

    def Test_mtsDouble(self):
        """Test mtsDouble"""
        variable = cisstMultiTaskPython.mtsDouble(4.0)
        # check type
        self.assertTrue(isinstance(variable, cisstMultiTaskPython.mtsDouble))
        self.assertTrue(isinstance(variable, cisstMultiTaskPython.mtsGenericObject))
        self.assertTrue(isinstance(variable, cisstCommonPython.cmnRegisteredObject))
        # check default value and modify
        self.assertTrue(variable.Data == 4.0)
        variable.Data = 8.0
        self.assertTrue(variable.Data == 8.0)

    def Test_mtsGenericObject(self):
        """Test mtsGenericObject methods"""
        variable = cisstMultiTaskPython.mtsInt(4)
        # check type
        self.assertTrue(isinstance(variable, cisstMultiTaskPython.mtsInt))
        self.assertTrue(isinstance(variable, cisstMultiTaskPython.mtsGenericObject))
        # check default timestamp and modify
        timestamp = variable.GetTimestamp()
        self.assertTrue(timestamp == 0.0)
        variable.SetTimestamp(10.0)
        timestamp = variable.GetTimestamp()
        self.assertTrue(timestamp == 10.0)
        # check default valid flag and modify
        valid = variable.GetValid()
        self.assertTrue(valid == True)
        variable.SetValid(False)
        valid = variable.GetValid()
        self.assertTrue(valid == False)
        

