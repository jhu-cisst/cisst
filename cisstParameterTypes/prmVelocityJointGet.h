// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-04-10
//
// Copyright (c) 2008-2023 Johns Hopkins University

/*!
\file
\brief Joint velocity query parameters.
*/


#ifndef _prmVelocityJointGet_h
#define _prmVelocityJointGet_h

// basic includes
#include <cisstMultiTask/mtsGenericObject.h>
#include <Eigen/Dense>
#include <cisstCommon/cmnDataFunctionsEigen.h>

// Always include last
#include <cisstParameterTypes/prmExport.h>

/*! motion command arguments for joint angle based motion
*/
class CISST_EXPORT prmVelocityJointGet: public mtsGenericObject
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    typedef mtsGenericObject BaseType;
    typedef prmVelocityJointGet ThisType;
    typedef unsigned int size_type;

    /*! default constructor - does nothing for now */
    inline prmVelocityJointGet(void):
        BaseType()
    {}

    /*! resizes the vector type members */

    inline prmVelocityJointGet(size_type size):
        BaseType()
    {
        SetSize(size);
    }

    void SetSize(size_type size);

    /*! constructor with all possible parameters */
    inline explicit prmVelocityJointGet(const Eigen::VectorXd& velocity):
        BaseType(),
        VelocityMember(velocity)
     {}

    /*! destructor */
    virtual ~prmVelocityJointGet();

    /*! Set and Get methods for the the velocity. */
    //@{
    CMN_DECLARE_MEMBER_AND_ACCESSORS(Eigen::VectorXd, Velocity);
    //@}

public:

    /*! Human readable output to stream. */
    void ToStream(std::ostream & outputStream) const override;

    /*! To stream raw data. */
    void ToStreamRaw(std::ostream & outputStream, const char delimiter = ' ',
                     bool headerOnly = false, const std::string & headerPrefix = "") const override;

    /*! Binary serialization */
    void SerializeRaw(std::ostream & outputStream) const override;

    /*! Binary deserialization */
    void DeSerializeRaw(std::istream & inputStream) override;

}; // _prmVelocityJointGet_h


CMN_DECLARE_SERVICES_INSTANTIATION(prmVelocityJointGet);


#endif // _prmVelocityJointGet_h

