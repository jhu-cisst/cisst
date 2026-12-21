// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Copyright (c) 2008-2023 Johns Hopkins University

#ifndef _prmGainParameters_h
#define _prmGainParameters_h

/*!
 *\file
 *\brief PID gain parameters (used for LoPoMoCo and MEI)
*/

#include <cisstMultiTask/mtsGenericObject.h>

// Always include last
#include <cisstParameterTypes/prmExport.h>


/*! So far all the memebers are public for sake of convenience
Only use getters unless you know what you are doing.
*/

class CISST_EXPORT prmGainParameters: public mtsGenericObject {
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    typedef mtsGenericObject    BaseType;

    int AxisNumber;
    double PGain;
    double IGain;
    double DGain;
    double AccelerationFF;
    double VelocityFF;
    double ILimit;
    double ErrorLimit;
    double Offset;
    double DACLimit;
    double OScale;
    double FrictionFF;
    prmGainParameters():
        mtsGenericObject(),
        AxisNumber(0),
        PGain(0),
        IGain(0),
        DGain(0),
        AccelerationFF(0),
        VelocityFF(0),
        ILimit(0),
        ErrorLimit(0),
        Offset(0),
        DACLimit(0),
        OScale(0),
        FrictionFF(0) {
    }

    prmGainParameters(const prmGainParameters & that):
        mtsGenericObject(that)
    {
        Assign(that);
    }

    ~prmGainParameters(){}

    void Assign(const prmGainParameters &that) {
        AxisNumber = that.AxisNumber;
        PGain = that.PGain; IGain = that.IGain; DGain = that.DGain;
        AccelerationFF = that.AccelerationFF; VelocityFF = that.VelocityFF;
        ILimit = that.ILimit; Offset = that.Offset;
        DACLimit = that.DACLimit; OScale = that.OScale;
        FrictionFF = that.FrictionFF;
        ErrorLimit = that.ErrorLimit;
    }
    prmGainParameters & operator= (const prmGainParameters &that) { this->Assign(that); return *this; }

    std::string HumanReadable(void) const override
    {
        std::ostringstream out;
        out << AxisNumber
        << ", " << PGain
        << ", " << IGain
        << ", " << DGain
        << ", " << AccelerationFF
        << ", " << VelocityFF
        << ", " << ILimit
        << ", " << ErrorLimit
        << ", " << Offset
        << ", " << DACLimit
        << ", " << OScale
        << ", " << FrictionFF;
        return out.str();
    }

    /*! Binary serialization */
    void SerializeBinary(std::ostream & outputStream) const override {

        BaseType::SerializeBinary(outputStream);

        cmnData<decltype(AxisNumber)>::SerializeBinary(AxisNumber, outputStream);
        cmnData<decltype(PGain)>::SerializeBinary(PGain, outputStream);
        cmnData<decltype(IGain)>::SerializeBinary(IGain, outputStream);
        cmnData<decltype(DGain)>::SerializeBinary(DGain, outputStream);
        cmnData<decltype(AccelerationFF)>::SerializeBinary(AccelerationFF, outputStream);
        cmnData<decltype(VelocityFF)>::SerializeBinary(VelocityFF, outputStream);
        cmnData<decltype(ILimit)>::SerializeBinary(ILimit, outputStream);
        cmnData<decltype(ErrorLimit)>::SerializeBinary(ErrorLimit, outputStream);
        cmnData<decltype(Offset)>::SerializeBinary(Offset, outputStream);
        cmnData<decltype(DACLimit)>::SerializeBinary(DACLimit, outputStream);
        cmnData<decltype(OScale)>::SerializeBinary(OScale, outputStream);
        cmnData<decltype(FrictionFF)>::SerializeBinary(FrictionFF, outputStream);

    }

    /*! Binary deserialization */
    void DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat) override {

        BaseType::DeSerializeBinary(inputStream, localFormat, remoteFormat);

        cmnData<decltype(AxisNumber)>::DeSerializeBinary(AxisNumber, inputStream, localFormat, remoteFormat);
        cmnData<decltype(PGain)>::DeSerializeBinary(PGain, inputStream, localFormat, remoteFormat);
        cmnData<decltype(IGain)>::DeSerializeBinary(IGain, inputStream, localFormat, remoteFormat);
        cmnData<decltype(DGain)>::DeSerializeBinary(DGain, inputStream, localFormat, remoteFormat);
        cmnData<decltype(AccelerationFF)>::DeSerializeBinary(AccelerationFF, inputStream, localFormat, remoteFormat);
        cmnData<decltype(VelocityFF)>::DeSerializeBinary(VelocityFF, inputStream, localFormat, remoteFormat);
        cmnData<decltype(ILimit)>::DeSerializeBinary(ILimit, inputStream, localFormat, remoteFormat);
        cmnData<decltype(ErrorLimit)>::DeSerializeBinary(ErrorLimit, inputStream, localFormat, remoteFormat);
        cmnData<decltype(Offset)>::DeSerializeBinary(Offset, inputStream, localFormat, remoteFormat);
        cmnData<decltype(DACLimit)>::DeSerializeBinary(DACLimit, inputStream, localFormat, remoteFormat);
        cmnData<decltype(OScale)>::DeSerializeBinary(OScale, inputStream, localFormat, remoteFormat);
        cmnData<decltype(FrictionFF)>::DeSerializeBinary(FrictionFF, inputStream, localFormat, remoteFormat);

        }

};

CMN_DECLARE_SERVICES_INSTANTIATION(prmGainParameters)
#endif
