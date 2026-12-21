// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-03-12
//
// Copyright (c) 2009-2023 Johns Hopkins University

/*!
  \file
  \brief Cartesian position move parameters.
*/


#ifndef _prmForceCartesianSet_h
#define _prmForceCartesianSet_h

#include <cisstParameterTypes/prmMotionBase.h>
#include <Eigen/Dense>
#include <cisstCommon/cmnDataFunctionsEigen.h>

// Always include last
#include <cisstParameterTypes/prmExport.h>

/*! Cartesian position motion command arguments - default motion is a line between the current position and the goal
*/

class CISST_EXPORT prmForceCartesianSet: public prmMotionBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
public:
    typedef prmMotionBase BaseType;

    // to prevent annoying macro issues:
    typedef Eigen::Vector<double, 6> ForceType;
    typedef Eigen::Array<bool, 6, 1> MaskType;

protected:
    /*! Set and Get methods for the reference frame for current
        force, mask, movinf and reference frames.  This is
        defined by a node in the transformation tree. */
    CMN_DECLARE_MEMBER_AND_ACCESSORS(ForceType, Force);
    CMN_DECLARE_MEMBER_AND_ACCESSORS(MaskType, Mask);

public:
    /*! default constructor */
    prmForceCartesianSet()
    {
        ForceMember.fill(0.0);
        MaskMember.fill(true);
    }

    /*!constructor with all parameters */
    prmForceCartesianSet(const ForceType & force,
                         const MaskType & mask):
        ForceMember(force),
        MaskMember(mask)
    {}

    inline void SetAll(double forceSet, bool mask)
    {
        ForceMember.fill(forceSet);
        MaskMember.fill(mask);
    }

    /*!destructor
     */
    virtual ~prmForceCartesianSet();

    /*! Human readable output to stream. */
    std::string HumanReadable(void) const override;

    /*! Delimited text and column names. */
    void SerializeText(std::ostream & output, char delimiter = ',') const override;
    std::string SerializeDescription(char delimiter = ',', const std::string & prefix = "") const override;
    void DeSerializeText(std::istream & input, char delimiter = ',') override;

    /*! Binary serialization */
    void SerializeBinary(std::ostream & outputStream) const override;

    /*! Binary deserialization */
    void DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat) override;

}; // _prmForceCartesianSet_h


CMN_DECLARE_SERVICES_INSTANTIATION(prmForceCartesianSet);


#endif // _prmForceCartesianSet_h
