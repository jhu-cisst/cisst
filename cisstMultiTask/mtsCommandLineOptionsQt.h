// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2026-02-20
//
// Copyright (c) 2026 Johns Hopkins University

#ifndef _mtsCommandLineOptionsQt_h
#define _mtsCommandLineOptionsQt_h

#include <cisstConfig.h>
#include <cisstMultiTask/mtsCommandLineOptions.h>
#include <cisstMultiTask/mtsExportQt.h>

class CISST_EXPORT mtsCommandLineOptionsQt: public mtsCommandLineOptions {
public:
    /*! Include 'Z' to offer --qt-zoom true/false (enabled by default).
        Omitting 'Z' from a custom option list disables font zoom in Apply. */
    mtsCommandLineOptionsQt(const std::string & options = "mcDSMWZ");
    ~mtsCommandLineOptionsQt() override {}
    void Apply(void) override;

    std::string QtStyle;
    bool QtZoom;
#if CISST_HAS_QTNODES
    bool ComponentViewer;
#endif
    bool LoggerWidget;
};

#endif // _mtsCommandLineOptionsQt_h
