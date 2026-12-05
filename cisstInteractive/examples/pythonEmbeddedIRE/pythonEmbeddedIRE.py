#!/usr/bin/python
# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author(s): Peter Kazanzides
# Created on: 2005-12-21
#
# Copyright (c) 2005-2025 Johns Hopkins University

import cisstCommonPython as cisstCommon
import SineGeneratorPython as SineGenerator

wave = cisstCommon.cmnObjectRegister.FindObject("SineGenerator")

print("Sine Wave: amplitude = %f, frequency = %f" % \
      (wave.GetAmplitude(), wave.GetFrequency()))

print("Use wave.SetAmplitude(X) to set amplitude to X")
print("Use wave.SetFrequency(Y) to set frequency to Y")
print("Use wave.SetFrequency(0) to pause output display")
