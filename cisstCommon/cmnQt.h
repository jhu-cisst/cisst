// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2017-12-19
//
// Copyright (c) 2017-2020 Johns Hopkins University

#pragma once

#ifndef _cmnQt_h
#define _cmnQt_h

#include <string>

// Always include last
#include <cisstCommon/cmnExportQt.h>

namespace cmnQt {
    void CISST_EXPORT QApplicationExitsOnCtrlC(void);

    /*! Enable Ctrl++/Ctrl+-/Ctrl+0 and Ctrl+wheel font zoom for all widget
        windows. Each window has independent zoom state. Call on the GUI thread
        after constructing QApplication. Disabling preserves the current zoom. */
    void CISST_EXPORT EnableFontZoom(bool enable = true);

    void CISST_EXPORT SetDarkMode(void);

    std::string CISST_EXPORT SetStyle(const std::string & qtStyle);
}

#endif // _cmnQt_h
