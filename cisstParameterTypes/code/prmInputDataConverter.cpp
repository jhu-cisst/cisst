// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2021-02-19
//
// Copyright (c) 2021 Johns Hopkins University

#include <cisstParameterTypes/prmInputDataConverter.h>

#include <cisstMultiTask/mtsInterfaceProvided.h>
#include <cisstParameterTypes/prmEventButton.h>

class prmInputDataConverterBase
{
public:
    inline prmInputDataConverterBase(const std::string & name):
        Name(name),
        FirstRun(true)
    {}

    virtual bool Update(const prmInputData & data) = 0;
    std::string Name; // for error messages
    bool FirstRun;

private:
    prmInputDataConverterBase();
};


class prmInputDataConverterProvidedButton: public prmInputDataConverterBase
{
public:
    mtsFunctionWrite Event;

    inline prmInputDataConverterProvidedButton(const std::string & name,
                                               const int inputIndex):
        prmInputDataConverterBase(name),
        Index(inputIndex)
    {}

    inline bool Update(const prmInputData & data) {
        // make sure the value exists at index
        if (Index < 0 || static_cast<size_t>(Index) >= data.DigitalInputs().size()) {
            return false;
        }
        // check if value is new, except for first run
        const bool value = data.DigitalInputs()[Index];
        if ((value == Previous) && !FirstRun) {
            return true;
        }
        FirstRun = false;
        // figure out which event to send
        if (data.DigitalInputs()[Index]) {
            Payload.Type() = prmEventButton::PRESSED;
        } else {
            Payload.Type() = prmEventButton::RELEASED;
        }
        Payload.SetValid(data.Valid());
        Payload.SetTimestamp(data.Timestamp());
        Event(Payload);
        // save last value to avoid repeating event
        Previous = value;
        return true;
    }

protected:
    prmEventButton Payload;
    bool Previous;
    int Index;
};

prmInputDataConverter::prmInputDataConverter(mtsComponent & component):
    mComponent(component),
    m_logger(component.Logger())
{
}

bool prmInputDataConverter::AddProvidedButton(const std::string & interfaceName,
                                              const int & indexInput)
{
    mtsInterfaceProvided * itf = mComponent.AddInterfaceProvided(interfaceName);
    if (itf) {
        prmInputDataConverterProvidedButton * converter
            = new prmInputDataConverterProvidedButton(interfaceName,
                                                      indexInput);
        itf->AddEventWrite(converter->Event, "Button", prmEventButton());
        mConverters.push_back(converter);
        return true;
    }
    m_logger->error("prmInputDataConverter::AddProvidedButton: failed to create new interface \"{}\"",
                    interfaceName);
    return false;
}

bool prmInputDataConverter::ConfigureJSON(const Json::Value & jsonConfig)
{
    for (unsigned int index = 0; index < jsonConfig.size(); ++index) {
        const Json::Value jsonConverter = jsonConfig[index];
        Json::Value jsonValue = jsonConverter["type"];
        if (jsonValue.empty()) {
            m_logger->error("prmInputDataConverter::ConfigureJSON: \"type\" is missing for converter #{}", index + 1);
            return false;
        }
        const std::string type = jsonValue.asString();
        // "factory"
        if (type == "interface-provided-button") {
            // get interface name and index
            jsonValue = jsonConverter["interface-name"];
            if (jsonValue.empty()) {
                m_logger->error("prmInputDataConverter::ConfigureJSON: \"interface-name\" is missing for converter #{}", index + 1);
                return false;
            }
            std::string interfaceName = jsonValue.asString();
            jsonValue = jsonConverter["index-input"];
            if (jsonValue.empty()) {
                m_logger->error("prmInputDataConverter::ConfigureJSON: \"index-input\" is missing for converter #{}", index + 1);
                return false;
            }
            int indexInput = jsonValue.asInt();
            // create converter
            if (!AddProvidedButton(interfaceName, indexInput)) {
                return false;
            }
        } else {
            m_logger->error("prmInputDataConverter::ConfigureJSON: \"type\" \"{}\" is not supported", type);
            return false;
        }
    }
    return true;
}

bool prmInputDataConverter::Update(const prmInputData & inputData)
{
    const ConvertersType::const_iterator end = mConverters.end();
    ConvertersType::const_iterator converter = mConverters.begin();
    for (; converter != end; ++converter) {
        if (!(*converter)->Update(inputData)) {
            m_logger->error("prmInputDataConverter::Update: converter \"{}\" failed", (*converter)->Name);
        }
    }
    return true;
}
