#!/usr/bin/python
# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author(s): Anton Deguet
# Created on: 2004-10-05
#
# Copyright (c) 2004-2025 Johns Hopkins University

print(">>>> In python script")

objectRegister = cisstCommon.cmnObjectRegister.Instance()

print(objectRegister.ToString())

derived1 = objectRegister.FindObject("derived1")
print("Class of derived1: ", derived1.__class__)

rederived1 = objectRegister.FindObject("rederived1")
print("Class of rederived1: ", rederived1.__class__)

print("Create and register derived2")
derived2 = myDerivedClass()
objectRegister.Register("derived2", derived2)

print("modifying derived1.FixedSizeVector()")
fixedVector1 = derived1.FixedSizeVector()
fixedVector1 /= 100

print(objectRegister.ToString())

print("<<<< Out of python script")

