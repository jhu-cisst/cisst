// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Simon Leonard
// Created on: 2009-11-11
//
// Copyright (c) 2009-2014 Johns Hopkins University

#ifndef _robFunction_h
#define _robFunction_h

#include <cisstRobot/robExport.h>


/*!
 \brief Base class for robot function

 \ingroup cisstRobot
*/
class CISST_EXPORT robFunction{

 protected:

    double t1; /*!< start time */
    double t2; /*!< stop time */

 public:

    robFunction( void );
    robFunction( double startTime, double stopTime );

    virtual ~robFunction() {}

    /*!
     \brief Set start and stop time

     \param startTime start time
     \param stopTime  stop time
    */
    void Set( double startTime, double stopTime );

    //! Return start time
    virtual double& StartTime( void );

    //! Return stop time
    virtual double& StopTime( void );

    //! Return duration
    virtual double Duration( void ) const;

};

#endif // _robFunction_h
