// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-02-06
//
// Copyright (c) 2009-2023 Johns Hopkins University

/*!
  \file
  \brief Cartesian force get parameters.
*/

#ifndef _prmForceCartesianGet_h
#define _prmForceCartesianGet_h

#include <cisstVector/vctFixedSizeVectorTypes.h>
#include <cisstMultiTask/mtsGenericObject.h>

// Always include last
#include <cisstParameterTypes/prmExport.h>

/*! Cartesian force get command argument */
class CISST_EXPORT prmForceCartesianGet: public mtsGenericObject
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

 public:
    typedef mtsGenericObject BaseType;

    typedef vctFixedSizeConstVectorRef<double, 3, 1> ConstForceType;
    typedef vctFixedSizeVectorRef<double, 3, 1> ForceType;

    typedef ConstForceType ConstTorqueType;
    typedef ForceType TorqueType;

    /*! default constructor */
    inline prmForceCartesianGet(void):
        mtsGenericObject()
    {}

    /*! constructor with all parameters */
    inline prmForceCartesianGet(const vctDouble6 & force):
        ForceMember(force)
    {
        this->MaskMember.SetAll(true);
    }

    /*!destructor
     */
    virtual ~prmForceCartesianGet();

    /*! Set and Get methods for force */
    //@{
    CMN_DECLARE_MEMBER_AND_ACCESSORS(vctDouble6, Force);
    //@}


    /*! Set and Get methods for mask */
    //@{
    CMN_DECLARE_MEMBER_AND_ACCESSORS(vctBool6, Mask);
    //@}
    CMN_DECLARE_MEMBER_AND_ACCESSORS(std::string, ReferenceFrame);
    CMN_DECLARE_MEMBER_AND_ACCESSORS(std::string, MovingFrame);

public:

    /*! Reference (const) to the first 3 elements (force part) of the
      "Force" vector. */
    inline ConstForceType F(void) const {
        return ConstForceType(ForceMember.Pointer(0));
    }

    /*! Reference to the first 3 elements (force part) of the "Force"
      vector. */
    inline ForceType F(void) {
        return ForceType(ForceMember.Pointer(0));
    }

    /*! Reference (const) to the last 3 elements (torque part) of the
      "Force" vector. */
    inline ConstTorqueType T(void) const {
        return ConstTorqueType(ForceMember.Pointer(3));
    }

    /*! Reference to the last 3 elements (torque part) of the "Force"
      vector. */
    inline TorqueType T(void) {
        return TorqueType(ForceMember.Pointer(3));
    }

    /*! Human readable output to stream. */
    void ToStream(std::ostream & outputStream) const override;

    /*! To stream raw data. */
    void ToStreamRaw(std::ostream & outputStream, const char delimiter = ' ',
                     bool headerOnly = false, const std::string & headerPrefix = "") const override;

    /*! Binary serialization */
    void SerializeRaw(std::ostream & outputStream) const override;

    /*! Binary deserialization */
    void DeSerializeRaw(std::istream & inputStream) override;

}; // _prmForceCartesianGet_h


CMN_DECLARE_SERVICES_INSTANTIATION(prmForceCartesianGet);


#endif // _prmForceCartesianGet_h
