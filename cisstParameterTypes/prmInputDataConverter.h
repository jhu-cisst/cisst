// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2021-02-19
//
// Copyright (c) 2021 Johns Hopkins University

#ifndef _prmInputDataConverter_h
#define _prmInputDataConverter_h

#include <cisstConfig.h> // for CISST_HAS_JSON
#include <cisstMultiTask/mtsComponent.h>
#include <cisstParameterTypes/prmInputData.h>

// Always include last
#include <cisstParameterTypes/prmExport.h>

class prmInputDataConverterBase;

/*! Class to create cisstMultiTask events/commands based on
  prmInputData.  This can be used to convert inputs from an analog to
  digital converter or Linux joystick to cisstMultiTask
  prmEventButton.  We could also add events with booleans or integers,
  and maybe converters that can take 3/6 values from joystick and
  convert to a cartesian position, orientation, velocity, twist or
  wrench. */
class CISST_EXPORT prmInputDataConverter
{
 public:
    prmInputDataConverter(mtsComponent & component);

#if CISST_HAS_JSON
    bool ConfigureJSON(const Json::Value & jsonConfig);
#endif // CISST_HAS_JSON

    bool AddProvidedButton(const std::string & interfaceName,
                           const int & indexInput);

    /*! Tell converters to update based on the latest input data. */
    bool Update(const prmInputData & inputData);

 protected:
    mtsComponent & mComponent;

    typedef std::list<prmInputDataConverterBase *> ConvertersType;
    ConvertersType mConverters;

    /*! Pointer on existing services.  This allows to use the class
      name and level of detail of the component using the
      prmInputDataConverter. */
    const cmnClassServicesBase * mComponentServices;

    /*! Methods use to emulate the cmnGenericObject interface used by
      CMN_LOG_CLASS macros. */
    //@{
    inline const cmnClassServicesBase * Services(void) const {
        return this->mComponentServices;
    }

    inline cmnLogger::StreamBufType * GetLogMultiplexer(void) const {
        return cmnLogger::GetMultiplexer();
    }
    //@}
};

#endif // _prmInputDataConverter_h
