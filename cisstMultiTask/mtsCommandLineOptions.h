// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2026-02-20
//
// Copyright (c) 2026 Johns Hopkins University

#ifndef _mtsCommandLineOptions_h
#define _mtsCommandLineOptions_h

#include <cisstCommon/cmnCommandLineOptions.h>
#include <cisstMultiTask/mtsExport.h>

class CISST_EXPORT mtsCommandLineOptions: public cmnCommandLineOptions {
public:
    /*! Add manager ('m') and collector ('c') JSON options when
        CISST_HAS_JSON is enabled.  Without JSON support, these options
        are unavailable and Apply rejects nonempty configuration lists. */
    mtsCommandLineOptions(const std::string & options = "mc");
    virtual ~mtsCommandLineOptions() {}
    virtual void Apply(void);

    std::list<std::string> ManagerConfig;
    std::list<std::string> CollectionConfig;
};

#endif // _mtsCommandLineOptions_h
