# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author: Anton Deguet
# Date: 2010-01-20
#
# Copyright (c) 2010-2026 Johns Hopkins University

import unittest
import numpy

import cisstVectorPython
from cisstVectorPython import vctFrm3

class FrameTest(unittest.TestCase):
    def setUp(self):
        """Call before every test case."""
        self.ZeroTranslation = numpy.zeros(3, numpy.float64)
        self.IdentityRotation = numpy.zeros((3, 3), numpy.float64)
        self.IdentityRotation[0, 0] = 1.0
        self.IdentityRotation[1, 1] = 1.0
        self.IdentityRotation[2, 2] = 1.0

    def tearDown(self):
        """Call after every test case."""
        
    def TestCreation(self):
        """Test default constructor."""
        frame = vctFrm3()
        translation = frame.Translation()
        translationIsZero = (self.ZeroTranslation == translation).all()
        self.assertTrue(translationIsZero)
        rotation = frame.Rotation()
        rotationIsIdentity = (self.IdentityRotation == rotation).all()
        self.assertTrue(rotationIsIdentity)

    def TestTranslationModification(self):
        """Test translation modification."""
        frame = vctFrm3()
        translation = frame.Translation()
        translation.fill(10.0)
        translationOtherRef = frame.Translation()
        translationsAreEqual = (translation == translationOtherRef).all()
        self.assertTrue(translationsAreEqual)

    def TestRotationModification(self):
        """Test rotation modification."""
        frame = vctFrm3()
        rotation = frame.Rotation()
        rotation[0, 0] = 0.0
        rotation[0, 1] = -1.0
        rotation[1, 0] = 1.0
        rotation[1, 1] = 0.0
        rotationOtherRef = frame.Rotation()
        rotationsAreEqual = (rotation == rotationOtherRef).all()
        self.assertTrue(rotationsAreEqual)
        self.assertTrue(numpy.linalg.det(rotation) == 1.0)
