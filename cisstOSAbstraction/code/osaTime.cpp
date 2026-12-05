// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Anton Deguet, Min Yang Jung
// Created on: 2004
//
// Copyright (c) 2004-2009 Johns Hopkins University

#include <ctime>
#include <iomanip>
#include <sstream>

#include <cisstCommon/cmnPortability.h>
#include <cisstCommon/cmnUnits.h>
#include <cisstCommon/cmnLogger.h>

#include <cisstOSAbstraction/osaTime.h>

void osaGetDateTimeString(std::string& output, char delimiter)
{
    const auto now = std::chrono::system_clock::now();
    osaGetDateTimeString(output, now, delimiter);
}

void osaGetDateTimeString(std::string& output, std::chrono::system_clock::time_point time, char delimiter)
{
    const std::time_t time_t = std::chrono::system_clock::to_time_t(time);
    const auto seconds = std::chrono::time_point_cast<std::chrono::seconds>(time);
    const std::tm* tm = std::localtime(&time_t);
    const int ms = std::chrono::duration_cast<std::chrono::milliseconds>(time - seconds).count();

    std::ostringstream oss;
    if (delimiter == ':') {
        oss << std::put_time(tm, "%Y")
            << "-"
            << std::put_time(tm, "%m")
            << "-"
            << std::put_time(tm, "%d")
            << " "
            << std::put_time(tm, "%H")
            << ":"
            << std::put_time(tm, "%M")
            << ":"
            << std::put_time(tm, "%S")
            << ":"
            << std::setfill('0') << std::setw(3) << ms;
    } else {
        oss << std::put_time(tm, "%Y")
            << delimiter
            << std::put_time(tm, "%m")
            << delimiter
            << std::put_time(tm, "%d")
            << delimiter
            << std::put_time(tm, "%H")
            << delimiter
            << std::put_time(tm, "%M")
            << delimiter
            << std::put_time(tm, "%S")
            << delimiter
            << std::setfill('0') << std::setw(3) << ms;
    }

    output = oss.str();
}

void osaGetDateString(std::string& output, std::chrono::system_clock::time_point time, char delimiter)
{
    const std::time_t time_t = std::chrono::system_clock::to_time_t(time);
    const std::tm* tm = std::localtime(&time_t);

    std::ostringstream oss;
    oss << std::put_time(tm, "%y")
        << delimiter
        << std::put_time(tm, "%m")
        << delimiter
        << std::put_time(tm, "%d");

    output = oss.str();
}

void osaGetTimeString(std::string& output, std::chrono::system_clock::time_point time, char delimiter)
{
    const std::time_t time_t = std::chrono::system_clock::to_time_t(time);
    const auto seconds = std::chrono::time_point_cast<std::chrono::seconds>(time);
    const std::tm* tm = std::localtime(&time_t);
    const int ms = std::chrono::duration_cast<std::chrono::milliseconds>(time - seconds).count();

    std::ostringstream oss;
    oss << std::put_time(tm, "%H")
        << delimiter
        << std::put_time(tm, "%M")
        << delimiter
        << std::put_time(tm, "%S")
        << delimiter
        << std::setfill('0') << std::setw(3) << ms;

    output = oss.str();
}

void osaGetTimeString(std::string& output)
{
    const auto now = std::chrono::system_clock::now();
    const auto now_t = std::chrono::system_clock::to_time_t(now);
    const std::tm* tm = std::localtime(&now_t);

    const std::string format = "%H:%M:%S";

    std::ostringstream oss;
    oss << std::put_time(tm, format.c_str()); 
    output = oss.str();
}

double getTimestamp(std::chrono::steady_clock::time_point time_point)
{
    return durationToSeconds(time_point.time_since_epoch());
}
