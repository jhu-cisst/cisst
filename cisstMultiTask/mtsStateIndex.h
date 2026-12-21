// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Peter Kazanzides
// Created on: 2004-04-30
//
// Copyright (c) 2004-2023 Johns Hopkins University

/*!
  \file
  \brief Defines an index used for mtsStateTable.
*/

#ifndef _mtsStateIndex_h
#define _mtsStateIndex_h

#include <cisstMultiTask/mtsGenericObject.h>
#include <cisstCommon/cmnSerializer.h>
#include <cisstCommon/cmnDeSerializer.h>

#include <cisstMultiTask/mtsExport.h>


/*!
  \ingroup cisstMultiTask

  The time indexing of state data is provided by the mtsStateIndex
  class.

  Each iteration of the Task Loop increments a tick counter, which is
  stored as an unsigned long.  (mtsTimeTicks). A mtsStateIndex object
  contains the following information: The tick value is stored in the
  mtsStateIndex class to act as a data validity check. This is used to
  ensure that the circular buffer has not wrapped around and
  overwritten the index entry between the time that the mtsStateIndex
  object was created and the time it was used.
 */
class CISST_EXPORT mtsStateIndex : public mtsGenericObject {

    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

 public:
    /*! TimeTicks are typedef'ed as unsigned long long (64 bits)*/
    typedef unsigned long long int TimeTicksType;

    /*! Base type */
    typedef mtsGenericObject BaseType;

 private:
	/*! The index into the set of circular buffers corresponding to
      the time */
	int TimeIndex;

	/*! The tick value corresponding to the time. */
	TimeTicksType TimeTicks;

	/*! The size of the circular buffer. */
	int BufferLength;

public:
    /*! Default constructor. Does nothing. */
    mtsStateIndex():
        BaseType(), TimeIndex(0), TimeTicks(0), BufferLength(0)
    {}

    /*! Default constructor. Does nothing. */
    mtsStateIndex(double timestamp, int index, TimeTicksType ticks, int Length):
        BaseType(timestamp, false /* automatic timestamp */, true /* valid */),
        TimeIndex(index), TimeTicks(ticks), BufferLength(Length)
    {}

	/*! Default destructor. Does nothing. */
	~mtsStateIndex() {}

    /*! The length of the circular buffer. */
    int Length(void) const {
        return BufferLength;
    }

    //*! Return the index into the circular buffer.*/
	int Index(void) const {
       return TimeIndex;
    }

	/*! Return the ticks corresponding to the time. */
	TimeTicksType Ticks(void) const {
        return TimeTicks;
    }

	/*!
	    Note that the increment operators are not defined for
	    this class, since we dont want future times.
	 */
	mtsStateIndex& operator--() {
		TimeTicks--;
		TimeIndex--;
		if (TimeIndex<0) {
            TimeIndex = BufferLength-1;
        }
		return *this;
	}

	/*! Overloaded operator */
	mtsStateIndex& operator-=(int number) {
		TimeTicks -= number;
		TimeIndex = static_cast<int>(TimeTicks % BufferLength);
		return *this;
	}

	/*! Overloaded operator */
	mtsStateIndex operator-(int number) {
		mtsStateIndex tmp = *this;
		return (tmp -= number);
	}

	/*! The comparison operators */
	bool operator==(const mtsStateIndex & that) const {
		return (TimeIndex == that.TimeIndex && TimeTicks == that.TimeTicks);
	}

	/*! Overloaded operator */
	bool operator!=(const mtsStateIndex & that) const {
		return !(*this == that);
	}

    /*! Human readable text output */
    std::string HumanReadable(void) const override;

    /*! Machine reabable text output */
    void SerializeText(std::ostream & output, char delimiter = ',') const override;
    std::string SerializeDescription(char delimiter = ',', const std::string & prefix = "") const override;
    void DeSerializeText(std::istream & input, char delimiter = ',') override;

    /*! Serialize the content of the object without any extra
      information, i.e. no class type nor format version.  The
      "receiver" is supposed to already know what to expect. */
    void SerializeBinary(std::ostream & outputStream) const override;

    /*! De-serialize the content of the object without any extra
      information, i.e. no class type nor format version. */
    void DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat) override;
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsStateIndex)

#endif // _mtsStateIndex_h
