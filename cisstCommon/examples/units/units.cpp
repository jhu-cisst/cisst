// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2008-08-21
//
// Copyright (c) 2008-2009 Johns Hopkins University

#include <iostream>
#include <cisstCommon/cmnUnits.h>
#include <cisstCommon/cmnLog.h>

int main(void) {
    double distance = 324.5 * cmn_mm;
    std::cout << fmt::format("Distance in internal units:   {:15.7f}\n", distance);
    std::cout << fmt::format("Distance in micrometers (um): {:15.7f}\n", cmnInternalTo_um(distance));
    std::cout << fmt::format("Distance in millimeters (mm): {:15.7f}\n", cmnInternalTo_mm(distance));
    std::cout << fmt::format("Distance in centimeters (cm): {:15.7f}\n", cmnInternalTo_cm(distance));
    std::cout << fmt::format("Distance in meters (m):       {:15.7f}\n", cmnInternalTo_m(distance));
    std::cout << fmt::format("Distance in kilometers (km):  {:15.7f}\n", cmnInternalTo_km(distance));

    double duration = 90.0 * cmn_minute;
    std::cout << fmt::format("Duration in internal units:        {:20.4f}\n", duration);
    std::cout << fmt::format("Duration in microseconds (us):     {:20.4f}\n", cmnInternalTo_us(duration));
    std::cout << fmt::format("Duration in milliseconds (ms):     {:20.4f}\n", cmnInternalTo_ms(duration));
    std::cout << fmt::format("Duration in seconds      (s) :     {:20.4f}\n", cmnInternalTo_s(duration));
    std::cout << fmt::format("Duration in minutes      (minute): {:20.4f}\n", cmnInternalTo_minute(duration));
    std::cout << fmt::format("Duration in hours        (hour):   {:20.4f}\n", cmnInternalTo_hour(duration));
    std::cout << fmt::format("Duration in days         (day):    {:20.4f} ({:06.2f}% of a day)\n",
                             cmnInternalTo_day(duration), cmnInternalTo_day(duration) * 100.0);

    return 0;
}
