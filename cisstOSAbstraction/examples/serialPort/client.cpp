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
    // serialPort.SetPortNumber(1);
    serialPort.SetPortName("/dev/tty.KeySerial1");
    serialPort.SetBaudRate(osaSerialPort::BaudRate1200);
    serialPort.SetCharacterSize(osaSerialPort::CharacterSize7);
    serialPort.SetParityChecking(osaSerialPort::ParityCheckingOdd);
    serialPort.SetStopBits(osaSerialPort::StopBitsOne);
    serialPort.SetFlowControl(osaSerialPort::FlowControlHardware);

    if (!serialPort.Open()) {
        std::cout << "Sorry, can't open serial port: " << serialPort.GetPortName() << std::endl;
        return 0;
    }

    char buffer[512];
    unsigned int bytesRead;

    // get serial/model
    serialPort.Write("\ex1_", 4);
    osaSleep(1s);
    bytesRead = serialPort.Read(buffer, 512);
    std::cout << "bytes read: " << bytesRead << std::endl;
    buffer[bytesRead] = '\0';
    std::cout << buffer << std::endl;

    // tare
    serialPort.Write("\eT", 2);
    // very stable K - L - M - very unstable N
    serialPort.Write("\eK", 2);

    while (true) {
        serialPort.Write("\eP", 2);
        osaSleep(0.2s);
        bytesRead = serialPort.Read(buffer, 512);
        std::cout << "bytes read: " << bytesRead << std::endl;
        buffer[bytesRead] = '\0';
        std::cout << buffer << std::endl;
    }
    return 0;
}
