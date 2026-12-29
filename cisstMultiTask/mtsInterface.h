// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides, Anton Deguet, Min Yang Jung
// Created on: 2008-11-13
//
// Copyright (c) 2008-2014 Johns Hopkins University

#ifndef _mtsInterface_h
#define _mtsInterface_h

#include <set>
#include <cisstCommon/cmnRegisteredObject.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>

// Always include last
#include <cisstMultiTask/mtsExport.h>


/*!
  \file
  \brief Declaration of mtsInterface
 */


/*!
  \ingroup cisstMultiTask

  Base class for all interfaces.
 */

class CISST_EXPORT mtsInterface: public cmnRegisteredObject
{
protected:

    /*! A string identifying the 'Name' of this interface. */
    const std::string Name;

    /*! Pointer on the device itself. */
    mtsComponent * Component;

    /*! Interface tags. */
    std::set<std::string> mTags;

    /*! Initializer */
    void Initialize(void);

 public:
    /*! Constructor. Sets the name.
        \param interfaceName Name of interface
    */
    mtsInterface(const std::string & interfaceName,
                 mtsComponent * component);

    /*! Default destructor. */
    virtual ~mtsInterface();

    /*! Returns the name of the interface. */
    const std::string & GetName(void) const;

    /*! Returns the name of the this interface as well as the
      component that owns the interface. */
    const std::string GetFullName(void) const;

    /*! Get a const pointer on the component */
    const mtsComponent * GetComponent(void) const;

    /*! Returns name of owner component */
    const std::string & GetComponentName(void) const;

    /*! Add a tag to the interface. */
    void AddTag(const std::string & tag);

    /*! Return all tags. */
    const std::set<std::string> & GetTags(void) const;

    /*! Return the spdlog logger for this interface (delegates to the owning
      component's logger when attached to a component). */
    const std::shared_ptr<spdlog::logger> & Logger(void) const override;
};


#endif // _mtsInterface_h

