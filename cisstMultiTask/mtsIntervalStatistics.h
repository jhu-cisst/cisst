// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Marcin Balicki, Anton Deguet
// Created on: 2010-03-31
//
// Copyright (c) 2010-2023 Johns Hopkins University

/*!
  \file
  \brief Statistical analysis for periodic signals
*/

#ifndef _mtsIntervalStatistics_h
#define _mtsIntervalStatistics_h

#include <functional>

#include <cisstCommon/cmnSerializer.h>
#include <cisstCommon/cmnDeSerializer.h>
#include <cisstMultiTask/mtsGenericObject.h>
#include <cisstMultiTask/mtsGenericObjectProxy.h>

#include <cisstMultiTask/mtsExport.h>

/*!
  \ingroup cisstMultiTask

   Calculate the statistics (avg,std,min,max) on the vector of data that is added one sample at time.
   AddSample checks if the statistics need to be recalculated after a given period elapses (eg 1sec).

 */
class CISST_EXPORT mtsIntervalStatistics : public mtsGenericObject {

    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

public:
    /*! TimeTicks are typedef'ed as unsigned long long (64 bits)*/
    typedef unsigned long long int TimeTicksType;

    /*! Base type */
    typedef mtsGenericObject BaseType;

    using Clock_t = std::chrono::steady_clock;

    /*! The measured period average. */
    double PeriodAvg() const {
        return mPeriodAvg;
    }

    /*! The measured standard deviation for period average. */
    double PeriodStdDev() const {
        return mPeriodStdDev;
    }

    /*! The measured minimum period of the task */
    double PeriodMin() const {
        return mPeriodMin;
    }

    /*! The measured maximum period of the task */
    double PeriodMax() const {
        return mPeriodMax;
    }

    /*! The measured compute time average. */
    double ComputeTimeAvg() const {
        return mComputeTimeAvg;
    }

    /*! The measured standard deviation for compute time average. */
    double ComputeTimeStdDev() const {
        return mComputeTimeStdDev;
    }

    /*! Get minimum compute time. */
    double ComputeTimeMin() const {
        return mComputeTimeMin;
    }

    /*! Get maximum compute time. */
    double ComputeTimeMax() const {
        return mComputeTimeMax;
    }

    /*! Get number of samples used for time window */
    unsigned int NumberOfSamples() const {
        return mNumberOfSamples;
    }

    /*! Get number of overruns, i.e. compute time greater than average
      period in previous interval. */
    unsigned int NumberOfOverruns() const {
        return mNumberOfOverruns;
    }

    /*! Time period between period statistics calculations */
    void SetStatisticsInterval(double time) {
        const std::chrono::duration<double> interval(time);
        mStatisticsInterval = std::chrono::duration_cast<Clock_t::duration>(interval);
    }

    /*! Get time period between period statistics calculations */
    double StatisticsInterval() const {
        using seconds_t = std::chrono::duration<double>;
        return std::chrono::duration_cast<seconds_t>(mStatisticsInterval).count();
    }

    /*! Add one sample to compute statistics */
    void Update(double sample, double computeTime);

    /*! Set callback to act on updated statistics */
    void SetCallback(const std::function<void(void)> & callback) {
        mCallback = callback;
    }

    template <class __classType>
    void SetCallback(void (__classType::*method)(void),
                            __classType * classInstantiation) {
        mCallback = [method, classInstantiation](void) {
            (classInstantiation->*method)();
        };
    }

    void Reset();

    void SetFromExisting(double periodAvg,
                         double periodStdDev,
                         double periodMin,
                         double periodMax,
                         double computeTimeAvg,
                         double computeTimeStdDev,
                         double computeTimeMin,
                         double computeTimeMax,
                         unsigned int numberOfSamples,
                         unsigned int numberOfOverruns,
                         Clock_t::duration statisticsInterval) {
        mPeriodAvg = periodAvg;
        mPeriodStdDev = periodStdDev;
        mPeriodMin = periodMin;
        mPeriodMax = periodMax;
        mComputeTimeAvg = computeTimeAvg;
        mComputeTimeStdDev = computeTimeStdDev;
        mComputeTimeMin = computeTimeMin;
        mComputeTimeMax = computeTimeMax;
        mNumberOfSamples = numberOfSamples;
        mNumberOfOverruns = numberOfOverruns;
        mStatisticsInterval = statisticsInterval;
    }

private:

    /*! Internal variables for statistics calculations */
    double mPeriodSum;
    double mPeriodSumSquares;
    double mPeriodRunningMin;
    double mPeriodRunningMax;
    double mComputeTimeSum;
    double mComputeTimeSumSquares;
    double mComputeTimeRunningMin;
    double mComputeTimeRunningMax;
    unsigned int mRunningNumberOfSamples;
    unsigned int mRunningNumberOfOverruns;
    Clock_t::time_point mLastUpdateTime;

    /*! Members that can be accessed after computation, actual stats */
    double mPeriodAvg;
    double mPeriodStdDev;
    double mPeriodMin;
    double mPeriodMax;
    double mComputeTimeAvg;
    double mComputeTimeStdDev;
    double mComputeTimeMin;
    double mComputeTimeMax;
    unsigned int mNumberOfSamples;
    unsigned int mNumberOfOverruns;

    /*! configuration. */
    Clock_t::duration mStatisticsInterval;

    /*! optional callback */
    std::function<void(void)> mCallback;

public:
    mtsIntervalStatistics();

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

CMN_DECLARE_SERVICES_INSTANTIATION(mtsIntervalStatistics)

#endif // _mtsIntervalStatistics_h
