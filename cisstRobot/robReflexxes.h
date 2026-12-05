// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Zerui Wang
// Created on: 2016-02-22
//
// Copyright (c) 2016 Johns Hopkins University

#ifndef _robReflexxes_h
#define _robReflexxes_h

// forward declarations for Reflexxes types
class ReflexxesAPI;
class RMLPositionInputParameters;
class RMLPositionOutputParameters;
class RMLPositionFlags;

#include <cisstVector/vctDynamicVectorTypes.h>

// Always include last
#include <cisstRobot/robExport.h>

/*!
  \brief Trajectory generator based on Reflexxes Type II Library

  Details can be found in www.reflexxes.com.

  \ingroup cisstRobot
*/
class CISST_EXPORT robReflexxes {

public:
    typedef enum {Reflexxes_NONE, Reflexxes_TIME, Reflexxes_PHASE} SynchronizationType;
    typedef enum {Reflexxes_UNDEFINDED, Reflexxes_WORKING,
                  Reflexxes_FINAL_STATE_REACHED, Reflexxes_ERROR} ResultType;

protected:
    bool mIsSet;                          /*!< To ensure we don't evaluate if the parameters are not set */
    size_t mDimension;                    /*!< Number of degrees of freedom */
    SynchronizationType mSynchronization; /*!< synchronization type we can set*/

    ReflexxesAPI * RML;
    RMLPositionInputParameters * IP;
    RMLPositionOutputParameters * OP;
    RMLPositionFlags * mFlags;
    ResultType mResultValue;
    double mTime;
    vctDoubleVec mCurrentAcceleration;

public:
    robReflexxes(void);
    robReflexxes(const vctDoubleVec & MaxVelocity,
                 const vctDoubleVec & MaxAcceleration,
                 const double CycleTime,
                 const SynchronizationType synchronization = Reflexxes_NONE);
    robReflexxes(const vctDoubleVec & MaxVelocity,
                 const vctDoubleVec & MaxAcceleration,
                 const vctDoubleVec & MaxJerk,
                 const double CycleTime,
                 const SynchronizationType synchronization = Reflexxes_NONE);

    ~robReflexxes();

    void Init(void);

    const ResultType & ResultValue(void) const;

    /*! Returns expected time left after last Evaluate call. */ 
    double Duration(void) const;
    
    const double & Time(void) const;
    void SetTime(const double & time);
    
    /*!  \brief Set target positions and velocities as well as desired
      maximum velocities and accelerations. All vectors must match the
      target position size.

      \param maximum velocities
      \param maximum acceleration
    */
    void Set(const vctDoubleVec & MaxVelocity,
             const vctDoubleVec & MaxAcceleration,
             const double CycleTime,
             const SynchronizationType synchronization = Reflexxes_NONE);

    void Set(const vctDoubleVec & MaxVelocity,
             const vctDoubleVec & MaxAcceleration,
             const vctDoubleVec & MaxJerk,
             const double CycleTime,
             const SynchronizationType synchronization = Reflexxes_NONE);

    /*
      \param current position
      \param current velocity
      \param target position
      \param target velocities
    */
    void Evaluate(vctDoubleVec & CurrentPosition,
                  vctDoubleVec & CurrentVelocity,
                  const vctDoubleVec & TargetPosition,
                  const vctDoubleVec & TargetVelocity);
};

#endif // _robReflexxes_h
