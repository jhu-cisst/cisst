// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2008-02-05
//
// Copyright (c) 2008-2023 Johns Hopkins University

#ifndef _prmMaskedVector_h
#define _prmMaskedVector_h

#include <cisstCommon/cmnDataFormat.h>
#include <cisstMultiTask/mtsGenericObject.h>
#include <cisstParameterTypes/prmExport.h>

#include <Eigen/Dense>
#include <cisstCommon/cmnDataFunctionsEigen.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>

template <class _elementType>
class prmMaskedVector: public mtsGenericObject
{
    // declare services, requires dynamic creation
    CMN_DECLARE_SERVICES_EXPORT_ALWAYS(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    typedef mtsGenericObject BaseType;
    typedef prmMaskedVector<_elementType> ThisType;
    typedef Eigen::VectorX<_elementType> DataType;
    typedef Eigen::ArrayX<bool> MaskType;

protected:
    /*! Vector of values for this container */
    //@{
    CMN_DECLARE_MEMBER_AND_ACCESSORS(DataType, Data);
    //@}

    /*! Masks for the cooresponding vector */
    //@{
    CMN_DECLARE_MEMBER_AND_ACCESSORS(MaskType, Mask);
    //@}

public:
    /*! Default constructor. */
    inline prmMaskedVector(void):
        DataMember(0),
        MaskMember(0)
    {}

    /*! Set vector same size for each element, this is required if the above constructor is not used
      Sets all elements to 0
    */
    inline void SetSize(const size_t size) {
        DataMember.resize(size);
        MaskMember.resize(size);
        DataMember.fill(0.0);
        MaskMember.fill(false);
    }

    /*! Constructor with memory allocation for a given size. */
    inline prmMaskedVector(const size_t size) {
        SetSize(size);
    }

    inline prmMaskedVector(const DataType& data, const MaskType& mask):
        DataMember(data),
        MaskMember(mask)
    {
        CMN_ASSERT(data.size() == mask.size());
    }

    /*! Copy constructor. */
    inline prmMaskedVector(const ThisType & otherVector):
        mtsGenericObject(otherVector),
        DataMember(otherVector.Data()),
        MaskMember(otherVector.Mask())
    {}

    /*! Default destructor, will call the destructor of the contained
      vector and free the memory. */
    inline ~prmMaskedVector() {}

    /*! To stream human readable output */

    /*! To stream human readable output */
    std::string HumanReadable(void) const override
    {
        std::ostringstream outputStream;
        outputStream << mtsGenericObject::HumanReadable();
        outputStream << ", " << DataMember << ", " << MaskMember;
        return outputStream.str();
    }

    /*! Binary serialization */
    void SerializeBinary(std::ostream & outputStream) const override {
        BaseType::SerializeBinary(outputStream);
        cmnData<MaskType>::SerializeBinary(MaskMember, outputStream);
        cmnData<DataType>::SerializeBinary(DataMember, outputStream);
    }

    /*! Binary deserialization */
    void DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat) override {
        BaseType::DeSerializeBinary(inputStream, localFormat, remoteFormat);
        cmnData<MaskType>::DeSerializeBinary(MaskMember, inputStream, localFormat, remoteFormat);
        cmnData<DataType>::DeSerializeBinary(DataMember, inputStream, localFormat, remoteFormat);
    }
};


// define some basic vectors
typedef prmMaskedVector<double> prmMaskedDoubleVec;
CMN_DECLARE_SERVICES_INSTANTIATION(prmMaskedDoubleVec);

typedef prmMaskedVector<float> prmMaskedFloatVec;
CMN_DECLARE_SERVICES_INSTANTIATION(prmMaskedFloatVec);

typedef prmMaskedVector<long> prmMaskedLongVec;
CMN_DECLARE_SERVICES_INSTANTIATION(prmMaskedLongVec);

typedef prmMaskedVector<unsigned long> prmMaskedULongVec;
CMN_DECLARE_SERVICES_INSTANTIATION(prmMaskedULongVec);

typedef prmMaskedVector<int> prmMaskedIntVec;
CMN_DECLARE_SERVICES_INSTANTIATION(prmMaskedIntVec);

typedef prmMaskedVector<unsigned int> prmMaskedUIntVec;
CMN_DECLARE_SERVICES_INSTANTIATION(prmMaskedUIntVec);

typedef prmMaskedVector<short> prmMaskedShortVec;
CMN_DECLARE_SERVICES_INSTANTIATION(prmMaskedShortVec);

typedef prmMaskedVector<unsigned short> prmMaskedUShortVec;
CMN_DECLARE_SERVICES_INSTANTIATION(prmMaskedUShortVec);

typedef prmMaskedVector<char> prmMaskedCharVec;
CMN_DECLARE_SERVICES_INSTANTIATION(prmMaskedCharVec);

typedef prmMaskedVector<unsigned char> prmMaskedUCharVec;
CMN_DECLARE_SERVICES_INSTANTIATION(prmMaskedUCharVec);

typedef prmMaskedVector<bool> prmMaskedBoolVec;
CMN_DECLARE_SERVICES_INSTANTIATION(prmMaskedBoolVec);

#endif // _prmMaskedVector_h
