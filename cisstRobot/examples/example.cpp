// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Zihan Chen
// Created on: 2013-08-14
//
// Copyright (c) 2013-2014 Johns Hopkins University

#include <iostream>
#include <fstream>
#include <cisstCommon/cmnPath.h>
#include <cisstVector/vctDynamicVectorTypes.h>
#include <cisstRobot/robManipulator.h>

#if CISST_HAS_JSON
#include <json/json.h>
#endif


int main(int CMN_UNUSED(argc), char ** CMN_UNUSED(argv))
{
    // log configuration
    cmnLogger::SetMask(CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskDefaultLog(CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskFunction(CMN_LOG_ALLOW_ALL);
    cmnLogger::AddChannel(std::cerr, CMN_LOG_ALLOW_ERRORS_AND_WARNINGS);

    cmnPath path;
    std::cout << path.GetWorkingDirectory() << std::endl;

#if CISST_HAS_JSON

    // open *.rob.json config file
    std::string fileName("/home/sleonard/puma560.rob");
    std::ifstream robotConfigFile(fileName.c_str());

    // load config file with JSON parser
    /*
    Json::Reader jreader;
    Json::Value  robotConfig;
    bool rc = jreader.parse(robotConfigFile, robotConfig);
    if (!rc) {
        std::cerr << jreader.getFormattedErrorMessages() << std::endl;
        return -1;
    }
    */
    
    // robManipulator with .rob file
    robManipulator robot;
    robot.LoadRobot(fileName);

    // robManipulator with .rob.json file
    //robManipulator robotJson;
    //robotJson.LoadRobot(robotConfig);

    // joint position all zero
    vctDoubleVec q(robot.links.size(), 0.0);
    vctDoubleVec qd(robot.links.size(), 0.0);
    vctDoubleVec qdd(robot.links.size(), 0.0);
    vctFixedSizeVector<double,6> f(0.0);
    //q[1] = 1;
    std::cout << robot.RNE_MDH(q, qd, qdd, f ) << std::endl;
    
#endif
}
