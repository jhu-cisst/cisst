// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Peter Kazanzides, Anton Deguet
// Created on: 2004-04-30
//
// Copyright (c) 2004-2010 Johns Hopkins University

/*!
  \file
  \brief Declaration of mtsInterfaceOutput
*/

#ifndef _mtsInterfaceOutput_h
#define _mtsInterfaceOutput_h

#include <cisstMultiTask/mtsInterface.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>


/*!
  \ingroup cisstMultiTask
*/
class CISST_EXPORT mtsInterfaceOutput: public mtsInterface
{
 public:
    mtsInterfaceOutput(const std::string & name, mtsComponent * component);
};

#endif // _mtsInterfaceOutput_h
