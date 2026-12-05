// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Simon Leonard
// Created on: 2009-11-11
//
// Copyright (c) 2009-2013 Johns Hopkins University

#include <cisstRobot/robFunction.h>
#include <cisstCommon/cmnLogger.h>

robFunction::robFunction( void ):
    t1( 0.0 ),
    t2 (0.0 )
{}

robFunction::robFunction( double startTime, double stopTime ){
    Set( startTime, stopTime);
}

void robFunction::Set( double startTime, double stopTime ){

    t1 = startTime;
    t2 = stopTime;

    if( t2 < t1 ){
        CMN_LOG_RUN_ERROR << CMN_LOG_DETAILS
                          << ": t2 = " << t2 
                          << " is less than or equal to t1 = " << t1
                          << std::endl;
    
    }
}

double& robFunction::StartTime( void ) { return t1; }
double& robFunction::StopTime( void ) { return t2; }
double robFunction::Duration( void ) const{ return t2-t1; }
