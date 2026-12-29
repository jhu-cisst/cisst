# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author: Anton Deguet
# Date: 2006-03-08
#
# Copyright (c) 2006-2026 Johns Hopkins University

import unittest

import cisstCommonPython
from cisstCommonPython import cmnObjectRegister
from cisstCommonPythonTestPython import cmnRegisteredPythonTestObject


class ObjectRegisterTest(unittest.TestCase):
    def setUp(self):
        """Call before every test case."""
        self.objectRegister = cisstCommonPython.cmnObjectRegister.Instance()
        self.path1 = cmnRegisteredPythonTestObject()
        self.objectRegister.Register("path1", self.path1);
        self.path2 = cmnRegisteredPythonTestObject()
        self.objectRegister.Register("path2", self.path2);

    def tearDown(self):
        """Remove entries before releasing their Python-owned objects."""
        self.objectRegister.Remove("path1")
        self.objectRegister.Remove("path2")

    def TestToString(self):
        """Test ToString."""
        content = self.objectRegister.__str__()
        print("Object register: ", content)

    def TestIterator(self):
        """Test iterator"""
        gotStopIteration = False
        path1found = False
        path2found = False
        try:
            try:
                it = self.objectRegister.__iter__()
                while True:
                    key, value = next(it)
                    if key == "path1":
                        path1found = True
                    if key == "path2":
                        path2found = True
            except StopIteration:
                gotStopIteration = True
        except:
            self.fail("Unexpected exception")
        self.assertTrue(gotStopIteration)
        self.assertTrue(path1found and path2found)

    def TestForLoop(self):
        """Test for loop"""
        path1found = False
        path2found = False
        for obj in self.objectRegister:
            key, value = obj
            if key == "path1":
                path1found = True
            if key == "path2":
                path2found = True
        self.assertTrue(path1found and path2found)
