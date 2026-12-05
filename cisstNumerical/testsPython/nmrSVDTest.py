# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author: Anton Deguet
# Date: 2005-08-14
#
# Copyright (c) 2005-2026 Johns Hopkins University

import unittest

# from cisstCommonPython import cmnTypeTraitsDouble
# from cisstVectorPython import vctDoubleMat
# from cisstVectorPython import vctDoubleVec
# from cisstNumericalPython import nmrSVDDynamicData
# from cisstNumericalPython import nmrSVD


# class SVDTest(unittest.TestCase):
#     def setUp(self):
#         """Call before every test case."""
#         self.dm1 = vctDoubleMat(5, 7)
#         self.dm1.Random(-10, 10)
#         self.dm2 = vctDoubleMat(7, 5)
#         self.dm2.Random(-10, 10)
        
#     def tearDown(self):
#         """Call after every test case."""
        
#     def TestSVD(self):
#         """Test SVD."""
#         svdData = nmrSVDDynamicData(self.dm1)
#         input = vctDoubleMat(self.dm1)
#         nmrSVD(self.dm1, svdData)
#         U = svdData.U()
#         Vt = svdData.Vt()
#         vectorS = svdData.S()
#         S = vctDoubleMat(input.rows(), input.cols())
#         S.SetAll(0.0)
#         S.Diagonal().Assign(vectorS)
#         SVt = vctDoubleMat(S.rows(), Vt.cols())
#         SVt.ProductOf(S, Vt)
#         USVt = vctDoubleMat(U.rows(), SVt.cols())
#         USVt.ProductOf(U, SVt)
#         error = (input - USVt).LinfNorm()
#         self.assertTrue(error < cmnTypeTraitsDouble.Tolerance())

