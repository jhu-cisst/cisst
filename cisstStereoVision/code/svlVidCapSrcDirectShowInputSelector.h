// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2009
//
// Copyright (c) 2006-2009 Johns Hopkins University

#ifndef _svlVidCapSrcDirectShowInputSelector_h
#define _svlVidCapSrcDirectShowInputSelector_h

#include <iostream>
#include <list>
#include "dshow.h"


class svlVidCapSrcDirectShowInputSelector
{
    typedef struct tagRouting {
        tagRouting *LeftRouting;
        tagRouting *RightRouting;
        LONG VideoInputIndex;
        LONG VideoOutputIndex;
        IAMCrossbar *Xbar;
        LONG InputPhysicalType;
        LONG OutputPhysicalType;
        int Depth;
    } _Routing;

public:
    svlVidCapSrcDirectShowInputSelector(IPin *pin);
    ~svlVidCapSrcDirectShowInputSelector();

    int GetInputCount();
    int GetInputType(int index);
    bool GetInputName(int index, std::string & name);
    bool SetInputIndex(int index);
    int GetInputIndex();

private:
    IPin *StartingPin;
    _Routing RoutingRoot;
    std::list<_Routing*> RoutingList;
    int CurrentRoutingIndex;

    bool BuildRoutingList(IPin *startinginputpin, _Routing *routing, int depth);
    bool DestroyRoutingList();
    bool GetCrossbarIPinAtIndex(IAMCrossbar *xbar, int pinindex, bool isinputpin, IPin **pin);
    bool GetCrossbarIndexFromIPin(IAMCrossbar *xbar, LONG *pinindex, bool isinputpin, IPin *pin);
};

#endif  // _svlVidCapSrcDirectShowInputSelector_h
