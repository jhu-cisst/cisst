// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-05-04
//
// Copyright (c) 2005-2010 Johns Hopkins University

#include <thread>

// include what is needed from cisst
#include <cisstOSAbstraction/osaSerialPort.h>
#include <cisstOSAbstraction/osaSleep.h>

// system includes
#include <iostream>

using namespace std::chrono_literals;

// main function
int main(void) {
    // add cout for all log
    cmnLogger::AddChannel(std::cout, CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskDefaultLog(CMN_LOG_ALLOW_ALL); // for cisstLog.txt
    cmnLogger::SetMaskClass("osaSerialPort", CMN_LOG_ALLOW_ALL);

    osaSerialPort serialPort;
    serialPort.SetPortNumber(1);
    serialPort.SetFlowControl(osaSerialPort::FlowControlSoftware);

    if (!serialPort.Open()) {
        std::cout << "Sorry, can't open serial port: " << serialPort.GetPortName() << std::endl;
        return 0;
    }

    char buffer[512];

    while (true) {
        if (serialPort.Read(buffer, 512) > 0) {
            std::cout << std::endl << buffer << std::endl;
        }
        osaSleep(100ms);
    }

    return 0;
}

