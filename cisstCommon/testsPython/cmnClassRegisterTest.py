# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author: Anton Deguet
# Date: 2006-03-08
#
# Copyright (c) 2005-2026 Johns Hopkins University

import unittest

import cisstCommonPython
from cisstCommonPython import cmnClassRegister
import cisstCommonPythonTestPython  # Register the test class.


class ClassRegisterTest(unittest.TestCase):
    def setUp(self):
        """Call before every test case."""
        self.classRegister = cisstCommonPython.cmnClassRegister.Instance()

    def tearDown(self):
        """Call after every test case."""

    def TestToString(self):
        """Test ToString."""
        content = self.classRegister.__str__()
        print("Class register: ", content)

    def TestIterator(self):
        """Test iterator"""
        gotStopIteration = False
        found_registered_object = False
        try:
            try:
                it = self.classRegister.__iter__()
                while True:
                    key, classInfo = next(it)
                    if classInfo.GetName() == "cmnRegisteredPythonTestObject":
                        found_registered_object = True
            except StopIteration:
                gotStopIteration = True
        except:
            self.fail("Unexpected exception")
        self.assertTrue(gotStopIteration)
        self.assertTrue(found_registered_object)

    def TestForLoop(self):
        """Test for loop"""
        found_registered_object = False
        for key, classInfo in self.classRegister:
            if classInfo.GetName() == "cmnRegisteredPythonTestObject":
                found_registered_object = True
        self.assertTrue(found_registered_object)
