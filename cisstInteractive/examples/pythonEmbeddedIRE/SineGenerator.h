// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2005-12-21
//
// Copyright (c) 2005-2011 Johns Hopkins University

#ifndef _SineGenerator_h
#define _SineGenerator_h

#include <cmath>
#include <cisstCommon/cmnGenericObject.h>
#include <cisstCommon/cmnConstants.h>

// code required for the DLL generation
#ifdef SineGenerator_EXPORTS
#define CISST_THIS_LIBRARY_AS_DLL
#endif
#include <cisstCommon/cmnExportMacros.h>
#undef CISST_THIS_LIBRARY_AS_DLL
// end of code for the DLL generation

class CISST_EXPORT SineGenerator: public cmnGenericObject {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);
    
protected:
    double Amplitude;
    double Frequency;
    double Output;
    
public:
    SineGenerator(double amp, double freq) : Amplitude(amp), Frequency(freq), Output(0.0) { }
    ~SineGenerator() {}

    double GetAmplitude() const { return Amplitude; }
    void SetAmplitude(double amp) {
		CMN_LOG_CLASS_RUN_ERROR << "Setting amplitude to " << amp << std::endl;
		Amplitude = amp;
	}

    double GetFrequency() const { return Frequency; }
    void SetFrequency(double freq) {
		CMN_LOG_CLASS_RUN_ERROR << "Setting frequency to " << freq << std::endl;
		Frequency = freq; }

    double ComputeOutput(double time)
    { Output = Amplitude*sin(2.0*cmnPI*Frequency*time); return Output; }

    double GetOutput() const { return Output; }
};

CMN_DECLARE_SERVICES_INSTANTIATION(SineGenerator)

#endif // _SineGenerator_h

