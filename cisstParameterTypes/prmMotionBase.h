// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Rajesh Kumar, Anton Deguet
// Created on: 2008-03-12
//
// Copyright (c) 2008 Johns Hopkins University

#ifndef _prmMotionBase_h
#define _prmMotionBase_h

// basic includes
#include <cisstMultiTask/mtsGenericObject.h>

#include <cisstParameterTypes/prmForwardDeclarations.h>


// Always include last
#include <cisstParameterTypes/prmExport.h>

/*!
  base class for motion arguments 
*/
class CISST_EXPORT prmMotionBase: public mtsGenericObject
{
 public:

    typedef mtsGenericObject BaseType;

    /* default constructor*/
    inline prmMotionBase():
        BlockingFlagMember(NO_WAIT),
        BlendingFactorMember(false),
        TimeLimitMember(0.0),
        IsPreemptableMember(true),
        IsCoordinatedMember(true),
        IsGoalOnlyMember(false)
    {}

    /*! Set all parameters
      \param 
    */
    inline prmMotionBase(const prmBlocking & blockingFlag, 
                         const bool & blendingFactor,
                         const double & timeLimit,
                         const bool & isPreemptable,
                         const bool & isCoordinated,
                         const bool & isGoalOnly
                         ):
        BlockingFlagMember(blockingFlag), 
        BlendingFactorMember(blendingFactor),
        TimeLimitMember(timeLimit),
        IsPreemptableMember(isPreemptable),
        IsCoordinatedMember(isCoordinated),
        IsGoalOnlyMember(isGoalOnly)
    {}
    
    /*! destructor
     */
    virtual ~prmMotionBase();
    
    /*! Set all parameters from the base class
      \param 
    */
    inline void SetBaseParameter(const prmBlocking & blockingFlag, 
                                 const bool & blendingFactor, 
                                 const double & timeLimit,
                                 const bool & isPreemptable,
                                 const bool & isCoordinated,
                                 const bool & isGoalOnly)
    { 
        this->BlockingFlagMember = blockingFlag; 
        this->BlendingFactorMember = blendingFactor; 
        this->TimeLimitMember = timeLimit; 
        this->IsPreemptableMember = isPreemptable; 
        this->IsCoordinatedMember = isCoordinated; 
        this->IsGoalOnlyMember = isGoalOnly; 
    }



    void SerializeText(std::ostream & output, char delimiter = ',') const override;
    std::string SerializeDescription(char delimiter = ',', const std::string & prefix = "") const override;
    void DeSerializeText(std::istream & input, char delimiter = ',') override;

    /*! Binary serialization */
    void SerializeBinary(std::ostream & outputStream) const override;

    /*! Binary deserialization */
    void DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat) override;

   
    /*! Set and get methods for blocking flag. */
    //@{
    CMN_DECLARE_MEMBER_AND_ACCESSORS(prmBlocking, BlockingFlag);
    //@}

    /*! Set and Get method for the blending parameter.  Whether or not
      to blend motions, and the tolerance (to be implemented later)
    */
    //@{
    CMN_DECLARE_MEMBER_AND_ACCESSORS(bool, BlendingFactor);
    //@}

    /*! Set and Get methods for TimeLimit.  Describes time allowed or
      requested for a motion.
    */
    //@{
    CMN_DECLARE_MEMBER_AND_ACCESSORS(double, TimeLimit);
    //@}

    /*! Set and Get methods for Preemptable parameter.  Default is
      true.*/
    //@{
    CMN_DECLARE_MEMBER_AND_ACCESSORS(bool, IsPreemptable);
    //@}

    /*! Set and Get methods for Coordinated parameter.  Force to sync
      motions between joints or rotation/translation to start and end
      at the same time by lowering speed on some joints. */
    //@{
    CMN_DECLARE_MEMBER_AND_ACCESSORS(bool, IsCoordinated);
    //@}

    /*! Set and Get methods for IsGoalOnly.
        if True Use current device settings for all except for goal .
        Eg. Accelerations,Velcities are chosen by the robot, 
        goal and motion base should be set by the user.
        False by default.
    */
    //@{
    CMN_DECLARE_MEMBER_AND_ACCESSORS(bool, IsGoalOnly);
    //@}


};


#endif  // _prmMotionBase_h
