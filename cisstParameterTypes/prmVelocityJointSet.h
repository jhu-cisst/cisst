// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-03-12
//
// Copyright (c) 2008-2023 Johns Hopkins University

/*!
\file
\brief Joint Velocity move parameters.
*/


#ifndef _prmVelocityJointSet_h
#define _prmVelocityJointSet_h

// basic includes
#include <cisstVector/vctDynamicVectorTypes.h>
#include <cisstParameterTypes/prmMotionBase.h>
#include <cisstParameterTypes/prmExport.h>

/*!
motion command arguments for joint angle velocity moves
*/
class CISST_EXPORT prmVelocityJointSet: public prmMotionBase
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);
protected:

    /*! Masks joints not involved in this move, true --> corresponding
    joint index velocities will be used */
    CMN_DECLARE_MEMBER_AND_ACCESSORS(vctBoolVec, Mask);

    /*! Unmasked elements (mask --> true) are only used if move is
    position guarded */
    CMN_DECLARE_MEMBER_AND_ACCESSORS(vctDoubleVec, Guard);

    /*! Joint velocity goals (mask -> true) indicates goals will be
    used in the move */
    CMN_DECLARE_MEMBER_AND_ACCESSORS(vctDoubleVec, Goal);

    /*! Corresponding accelerations where needed */
    CMN_DECLARE_MEMBER_AND_ACCESSORS(vctDoubleVec, Acceleration);

    /*! Corresponding accelerations where applicable */
    CMN_DECLARE_MEMBER_AND_ACCESSORS(vctDoubleVec, Deceleration);

    /*! true --> move at specified velocity until
    MoveVelocityJointSet.goal for ANY is reached */
    CMN_DECLARE_MEMBER_AND_ACCESSORS(bool, IsPositionGuarded);

public:

    typedef prmMotionBase BaseType;
    typedef unsigned int size_type;

    /*! default constructor */
    inline prmVelocityJointSet():
    BaseType()
    {}

    /*! this constructor sets the size of the vector type members */
    inline prmVelocityJointSet(size_type size):
        BaseType()
    {
        SetSize(size);
    }

    void SetSize(size_type size);

    /*! constructor with all parameters */
    prmVelocityJointSet(const vctBoolVec & mask,
                        const vctDoubleVec & guard,
                        const vctDoubleVec & velocity,
                        const vctDoubleVec & acceleration,
                        const vctDoubleVec & deceleration,
                        const bool & isPositionGuarded):
        BaseType(),
        MaskMember(mask),
        GuardMember(guard),
        GoalMember(velocity),
        AccelerationMember(acceleration),
        DecelerationMember(deceleration),
        IsPositionGuardedMember(isPositionGuarded)
    {}

    /*! destructor */
    virtual ~prmVelocityJointSet();


    /*! Binary serialization */
    void SerializeRaw(std::ostream & outputStream) const override;

    /*! Binary deserialization */
    void DeSerializeRaw(std::istream & inputStream) override;


}; // _prmVelocityJointSet_h

CMN_DECLARE_SERVICES_INSTANTIATION(prmVelocityJointSet);

#endif

