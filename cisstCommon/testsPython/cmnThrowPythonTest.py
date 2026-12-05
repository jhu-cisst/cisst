# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author(s): Anton Deguet
# Created on: 2018-05-10
#
# Copyright (c) 2018 Johns Hopkins University

import unittest

import cisstCommonPythonTestPython

class ThrowTest(unittest.TestCase):

    def setUp(self):
        pass

    def Test_cmnThrow(self):
        self.CObject = cisstCommonPythonTestPython.cmnThrowPythonTest()

        # test that we got a RuntimeError from SWIG
        exceptionOccurred = False
        exceptionWasRuntimeError = False
        try:
            self.CObject.ThisWillThrowRuntimeError()
        except (RuntimeError):
            exceptionOccurred = True
            exceptionWasRuntimeError = True
        assert(exceptionOccurred)
        assert(exceptionWasRuntimeError)

        # SWIG converts all error to RuntimeError
        exceptionOccurred = False
        exceptionWasRuntimeError = False
        try:
            self.CObject.ThisWillThrowLogicError()
        except (RuntimeError):
            exceptionOccurred = True
            exceptionWasRuntimeError = True
        except:
            print("other error?")
            exceptionOccurred = True
            exceptionWasRuntimeError = False
        assert(exceptionOccurred)
        assert(exceptionWasRuntimeError)

        # self.CObject.ThisWillThrowWithoutSpecification()
