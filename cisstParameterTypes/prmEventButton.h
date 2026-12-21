// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Rajesh Kumar
// Created on: 2008-04-08
//
// Copyright (c) 2008-2025 Johns Hopkins University

/*!
  \file
  \brief Button Event payload
*/


#ifndef _prmEventButton_h
#define _prmEventButton_h

#include <cisstMultiTask/mtsGenericObject.h>

// Always include last
#include <cisstParameterTypes/prmExport.h>

/*! Button event payload */
class CISST_EXPORT prmEventButton: public mtsGenericObject
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

 public:
    typedef mtsGenericObject BaseType;
    typedef enum {PRESSED, RELEASED, CLICKED, DOUBLE_CLICKED, UNDEFINED} EventType;

 public:
    /*! Default constructor */
    inline prmEventButton():
        TypeMember(UNDEFINED)
    {}

    /*! Constructor with all parameters. */
    inline prmEventButton(const EventType & type):
        TypeMember(type)
    {}

    /*! Copy constructor */
    inline prmEventButton(const prmEventButton & other):
        BaseType(other),
        TypeMember(other.TypeMember)
    {}

    /*! Destructor */
    virtual ~prmEventButton();

    /*! Assignment operator */
    inline prmEventButton & operator = (const prmEventButton & other)
    {
        BaseType::operator = (other);
        TypeMember = other.TypeMember;
        return *this;
    }

    /*! Set and Get methods for event type. */
    //@{
    CMN_DECLARE_MEMBER_AND_ACCESSORS(EventType, Type);
    //@}

public:

    /*! Human-readable output */
    std::string HumanReadable(void) const override;

    /*! Delimited text and column names. */
    void SerializeText(std::ostream & output, char delimiter = ',') const override;
    std::string SerializeDescription(char delimiter = ',', const std::string & prefix = "") const override;
    void DeSerializeText(std::istream & input, char delimiter = ',') override;

    /*! Binary serialization */
    void SerializeBinary(std::ostream & outputStream) const override;

    /*! Binary deserialization */
    void DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat) override;

};


CMN_DECLARE_SERVICES_INSTANTIATION(prmEventButton);


#endif  // _prmEventButton_h
