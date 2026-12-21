// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Marcin Balicki, Anton Deguet
// Created on: 2010-03-31
//
// Copyright (c) 2004-2019 Johns Hopkins University

#include <cisstMultiTask/mtsIntervalStatistics.h>
#include <cisstMultiTask/mtsDataFunctionsChrono.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>

using namespace std::chrono_literals;

CMN_IMPLEMENT_SERVICES(mtsIntervalStatistics);

mtsIntervalStatistics::mtsIntervalStatistics():
    mtsGenericObject(),
    mPeriodAvg(0.0),
    mPeriodStdDev(0.0),
    mPeriodMin(0.0),
    mPeriodMax(0.0),
    mComputeTimeAvg(0.0),
    mComputeTimeStdDev(0.0),
    mComputeTimeMin(0.0),
    mComputeTimeMax(0.0),
    mNumberOfSamples(0),
    mNumberOfOverruns(0),
    mStatisticsInterval(1s)
{
    Reset();
}


std::string mtsIntervalStatistics::HumanReadable(void) const
{
    std::ostringstream outputStream;
    outputStream << "TimeStamp: " << TimestampMember // 1
                 << " PeriodAvg: " << mPeriodAvg
                 << " PeriodStdDev: " << mPeriodStdDev
                 << " PeriodMin: " << mPeriodMin
                 << " PeriodMax: " << mPeriodMax // 5
                 << " ComputeTimeAvg: " << mComputeTimeAvg
                 << " ComputeTimeStdDev: " << mComputeTimeStdDev
                 << " ComputeTimeMin: " << mComputeTimeMin
                 << " ComputeTimeMax: " << mComputeTimeMax
                 << " NumberOfSamples: " << mNumberOfSamples // 10
                 << " NumberOfOverruns: " << mNumberOfOverruns
                 << " StatisticsInterval: " << StatisticsInterval();
    return outputStream.str();
}


void mtsIntervalStatistics::SerializeText(std::ostream & output, char delimiter) const
{
    mtsGenericObject::SerializeText(output, delimiter);
    cmnDataSerializeTextFields(output, delimiter, mPeriodAvg, mPeriodStdDev, mPeriodMin, mPeriodMax,
        mComputeTimeAvg, mComputeTimeStdDev, mComputeTimeMin, mComputeTimeMax,
        mNumberOfSamples, mNumberOfOverruns, StatisticsInterval());
}

std::string mtsIntervalStatistics::SerializeDescription(char delimiter, const std::string & prefix) const
{
    const std::string name = prefix.empty() ? "" : prefix + ".";
    return mtsGenericObject::SerializeDescription(delimiter, prefix)
        + delimiter + name + "PeriodAvg"
        + delimiter + name + "PeriodStdDev"
        + delimiter + name + "PeriodMin"
        + delimiter + name + "PeriodMax"
        + delimiter + name + "ComputeTimeAvg"
        + delimiter + name + "ComputeTimeStdDev"
        + delimiter + name + "ComputeTimeMin"
        + delimiter + name + "ComputeTimeMax"
        + delimiter + name + "NumberOfSamples"
        + delimiter + name + "NumberOfOverruns"
        + delimiter + name + "StatisticsInterval";
}

void mtsIntervalStatistics::DeSerializeText(std::istream & input, char delimiter)
{
    mtsGenericObject::DeSerializeText(input, delimiter);
    double interval;
    cmnDataDeSerializeTextFields(input, delimiter, mPeriodAvg, mPeriodStdDev, mPeriodMin, mPeriodMax,
        mComputeTimeAvg, mComputeTimeStdDev, mComputeTimeMin, mComputeTimeMax,
        mNumberOfSamples, mNumberOfOverruns, interval);
    SetStatisticsInterval(interval);
}


void mtsIntervalStatistics::SerializeBinary(std::ostream & outputStream) const
{
    mtsGenericObject::SerializeBinary(outputStream);
    cmnData<decltype(mPeriodAvg)>::SerializeBinary(mPeriodAvg, outputStream);
    cmnData<decltype(mPeriodStdDev)>::SerializeBinary(mPeriodStdDev, outputStream);
    cmnData<decltype(mPeriodMin)>::SerializeBinary(mPeriodMin, outputStream);
    cmnData<decltype(mPeriodMax)>::SerializeBinary(mPeriodMax, outputStream); // 5
    cmnData<decltype(mComputeTimeAvg)>::SerializeBinary(mComputeTimeAvg, outputStream);
    cmnData<decltype(mComputeTimeStdDev)>::SerializeBinary(mComputeTimeStdDev, outputStream);
    cmnData<decltype(mComputeTimeMin)>::SerializeBinary(mComputeTimeMin, outputStream);
    cmnData<decltype(mComputeTimeMax)>::SerializeBinary(mComputeTimeMax, outputStream);
    cmnData<decltype(mNumberOfSamples)>::SerializeBinary(mNumberOfSamples, outputStream); // 10
    cmnData<decltype(mNumberOfOverruns)>::SerializeBinary(mNumberOfOverruns, outputStream);
    cmnData<decltype(mStatisticsInterval)>::SerializeBinary(mStatisticsInterval, outputStream);
}

void mtsIntervalStatistics::DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat)
{
    mtsGenericObject::DeSerializeBinary(inputStream, localFormat, remoteFormat);
    cmnData<decltype(mPeriodAvg)>::DeSerializeBinary(mPeriodAvg, inputStream, localFormat, remoteFormat);
    cmnData<decltype(mPeriodStdDev)>::DeSerializeBinary(mPeriodStdDev, inputStream, localFormat, remoteFormat);
    cmnData<decltype(mPeriodMin)>::DeSerializeBinary(mPeriodMin, inputStream, localFormat, remoteFormat);
    cmnData<decltype(mPeriodMax)>::DeSerializeBinary(mPeriodMax, inputStream, localFormat, remoteFormat); // 5
    cmnData<decltype(mComputeTimeAvg)>::DeSerializeBinary(mComputeTimeAvg, inputStream, localFormat, remoteFormat);
    cmnData<decltype(mComputeTimeStdDev)>::DeSerializeBinary(mComputeTimeStdDev, inputStream, localFormat, remoteFormat);
    cmnData<decltype(mComputeTimeMin)>::DeSerializeBinary(mComputeTimeMin, inputStream, localFormat, remoteFormat);
    cmnData<decltype(mComputeTimeMax)>::DeSerializeBinary(mComputeTimeMax, inputStream, localFormat, remoteFormat);
    cmnData<decltype(mNumberOfSamples)>::DeSerializeBinary(mNumberOfSamples, inputStream, localFormat, remoteFormat); // 10
    cmnData<decltype(mNumberOfOverruns)>::DeSerializeBinary(mNumberOfOverruns, inputStream, localFormat, remoteFormat);
    cmnData<decltype(mStatisticsInterval)>::DeSerializeBinary(mStatisticsInterval, inputStream, localFormat, remoteFormat);
}

void mtsIntervalStatistics::Update(const double period, const double computeTime)
{
    // update number of samples
    mRunningNumberOfSamples++;

    // check for min period
    if (period < mPeriodRunningMin) {
        mPeriodRunningMin = period;
    }
    // check for max period
    if (period > mPeriodRunningMax) {
        mPeriodRunningMax = period;
    }
    // for avg and std dev
    mPeriodSum += period;
    mPeriodSumSquares += period * period;

    // check for min compute time
    if (computeTime < mComputeTimeRunningMin) {
        mComputeTimeRunningMin = computeTime;
    }
    // check for max compute time
    if (computeTime > mComputeTimeRunningMax) {
        mComputeTimeRunningMax = computeTime;
    }
    // for avg and std dev
    mComputeTimeSum += computeTime;
    mComputeTimeSumSquares += computeTime * computeTime;

    // count overruns compared to previous average, use number of
    // samples to see if an average has already be calculated
    if ((mNumberOfSamples > 0)
        && (computeTime > mPeriodAvg)) {
        mRunningNumberOfOverruns++;
    }

    // check to see if the statistics need to be to be updated
    // reset the counters and save the data
    const auto currentTime = Clock_t::now();
    if (currentTime > (mLastUpdateTime + mStatisticsInterval)) {
        // save counters
        mNumberOfSamples = mRunningNumberOfSamples;
        mNumberOfOverruns = mRunningNumberOfOverruns;

        // calculate the avg
        mPeriodAvg = mPeriodSum / static_cast<double>(mNumberOfSamples);
        // std = sqrt(sum(Xi^2) / N - avg^2): see std dev wiki
        mPeriodStdDev = sqrt((mPeriodSumSquares /
                              static_cast<double>(mNumberOfSamples)) - (mPeriodAvg * mPeriodAvg));
        // calculate the avg
        mComputeTimeAvg = mComputeTimeSum / static_cast<double>(mNumberOfSamples);
        // std = sqrt(sum(Xi^2) / N - avg^2): see std dev wiki
        mComputeTimeStdDev = sqrt((mComputeTimeSumSquares /
                                   static_cast<double>(mNumberOfSamples)) - (mComputeTimeAvg * mComputeTimeAvg));

        // save min/max
        mPeriodMin = mPeriodRunningMin;
        mPeriodMax = mPeriodRunningMax;
        mComputeTimeMin = mComputeTimeRunningMin;
        mComputeTimeMax = mComputeTimeRunningMax;

        // timestamp this data
        this->Valid() = true;
        this->Timestamp() = getTimestamp(currentTime);

        // finally call user code to act on updated data
        if (mCallback) {
            mCallback();
        }

        // reset
        Reset();
    }
}

void mtsIntervalStatistics::Reset(void)
{
    mRunningNumberOfSamples = 0;
    mRunningNumberOfOverruns = 0;
    mPeriodSum = 0.0;
    mPeriodSumSquares = 0.0;
    mPeriodRunningMin = cmnTypeTraits<double>::MaxPositiveValue();
    mPeriodRunningMax = cmnTypeTraits<double>::MinPositiveValue();
    mComputeTimeSum = 0.0;
    mComputeTimeSumSquares = 0.0;
    mComputeTimeRunningMin = cmnTypeTraits<double>::MaxPositiveValue();
    mComputeTimeRunningMax = cmnTypeTraits<double>::MinPositiveValue();
    mLastUpdateTime = Clock_t::now();
}
