// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ankur Kapoor, Min Yang Jung, Anton Deguet
// Created on: 2004-04-30
//
// Copyright (c) 2004-2025 Johns Hopkins University

#include <cisstMultiTask/mtsStateTable.h>

#include <cisstCommon/cmnAssert.h>
#include <cisstMultiTask/mtsCollectorState.h>
#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsGenericObjectProxy.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstOSAbstraction/osaTime.h>

#include <chrono>
#include <iostream>
#include <string>

using namespace std::chrono_literals;

void mtsStateTable::IndexRange::SerializeText(std::ostream & output, char delimiter) const
{
    mtsGenericObject::SerializeText(output, delimiter);
    output << delimiter;
    First.SerializeText(output, delimiter);
    output << delimiter;
    Last.SerializeText(output, delimiter);
}

std::string mtsStateTable::IndexRange::SerializeDescription(char delimiter, const std::string & prefix) const
{
    const std::string name = prefix.empty() ? "" : prefix + ".";
    return mtsGenericObject::SerializeDescription(delimiter, prefix)
        + delimiter + First.SerializeDescription(delimiter, name + "First")
        + delimiter + Last.SerializeDescription(delimiter, name + "Last");
}

void mtsStateTable::IndexRange::DeSerializeText(std::istream & input, char delimiter)
{
    mtsGenericObject::DeSerializeText(input, delimiter);
    cmnDataDeSerializeTextDelimiter(input, delimiter, "IndexRange");
    First.DeSerializeText(input, delimiter);
    cmnDataDeSerializeTextDelimiter(input, delimiter, "IndexRange");
    Last.DeSerializeText(input, delimiter);
}


mtsStateTable::mtsStateTable(size_t size, const std::string & name):
    HistoryLength(size),
    IndexWriter(0),
    IndexReader(0),
    IndexDelayed(0),
    Delay(0),
    AutomaticAdvanceFlag(true),
    StateVector(0),
    StateVectorDataNames(0),
    Ticks(size, mtsStateIndex::TimeTicksType(0)),
    Tic(Clock_t::time_point::min()),
    Toc(Clock_t::time_point::min()),
    Period(Clock_t::duration::zero()),
    SumOfPeriods(0.0),
    AveragePeriod(0.0),
    Name(name)
{
    // make sure history length is at least 3
    if (HistoryLength < 3) {
        this->Logger()->info("constructor: history length set to 3 (minimum required)");
        HistoryLength = 3;
    }

    // set the default number of elements for data collection batch
    DataCollection.BatchSize = HistoryLength / 3;
    if (DataCollection.BatchSize == 0) {
        DataCollection.BatchSize = 1;
    }

    DataCollection.TimeIntervalForProgressEvent = std::chrono::duration_cast<Clock_t::duration>(1.0ms);
    DataCollection.BatchRange.SetValid(true);
    DataCollection.BatchRange.SetAutomaticTimestamp(false);

    // Add Tic and Toc to the StateTable. We add Toc first, to make things easier
    // in mtsStateTable::Advance.  Do not change this.
    TocId = NewElement("Toc", &Toc);
    TicId = NewElement("Tic", &Tic);
    // Add Period to the StateTable.
    PeriodId = NewElement("Period", &Period);

    // Add statistics
    NewElement("PeriodStatistics", &PeriodStats);
}

mtsStateTable::~mtsStateTable()
{
    // remove all elements from the state table
    for (size_t index = 0; index < StateVector.size(); ++index) {
        // accessor
        delete StateVectorAccessors.back();
        StateVectorAccessors.pop_back();
        // name
        StateVectorDataNames.pop_back();
        // element pointers
        StateVectorElements.pop_back();
        // actual data
        delete StateVector.back();
        StateVector.pop_back();
    }
}

bool mtsStateTable::SetSize(const size_t size) {
    if (this->HistoryLength == size) {
        return true;
    }

    this->HistoryLength = size;

    for (unsigned int j = 0; j < StateVector.size(); j++)  {
        if (StateVector[j]) {
            StateVector[j]->SetSize(this->HistoryLength);
        }
    }

    return true;
}


/* All the const methods that can be called from reader or writer */
mtsStateIndex mtsStateTable::GetIndexReader(void) const {
    size_t tmp = IndexReader;
    const double timestamp = getTimestamp(Tic.Data);
    return mtsStateIndex(timestamp, static_cast<int>(tmp), Ticks[tmp], static_cast<int>(HistoryLength));
}

mtsStateIndex mtsStateTable::GetIndexDelayed(void) const {
    size_t tmp = IndexDelayed;
    const double timestamp = getTimestamp(Tic.Data);
    return mtsStateIndex(timestamp, static_cast<int>(tmp), Ticks[tmp], static_cast<int>(HistoryLength));
}

size_t mtsStateTable::SetDelay(size_t newDelay) {
    size_t currentDelay = this->Delay;
    this->Delay = newDelay;
    return currentDelay;
}


mtsStateTable::AccessorBase * mtsStateTable::GetAccessorByName(const std::string & name) const
{
    for (size_t i = 0; i < StateVectorDataNames.size(); i++) {
        if (name == StateVectorDataNames[i]) {
            return StateVectorAccessors[i];
        }
    }

    return nullptr;
}


mtsStateTable::AccessorBase * mtsStateTable::GetAccessorByName(const char * name) const
{
    return GetAccessorByName(std::string(name));
}

mtsStateTable::AccessorBase * mtsStateTable::GetAccessorById(const size_t id) const{
    return StateVectorAccessors[id];
}


/* All the non-const methods that can be called from writer only */
mtsStateIndex mtsStateTable::GetIndexWriter(void) const {
    const double timestamp = getTimestamp(Tic.Data);
    return mtsStateIndex(timestamp, static_cast<int>(IndexWriter), Ticks[IndexWriter], static_cast<int>(HistoryLength));
}


bool mtsStateTable::Write(mtsStateDataId id, const mtsGenericObject & object) {
    bool result;
    CMN_ASSERT(id != -1);
    if (id == -1) {
        this->Logger()->error("Write: object must be created using NewElement");
        return false;
    }
    if (!StateVector[id]) {
        this->Logger()->error("Write: no state data array corresponding to given id: {}", id);
        return false;
    }
    result = StateVector[id]->Set(IndexWriter, object);
    if (!result) {
        this->Logger()->error("Write: error setting data array value in id: {}", id);
    }
    return result;
}


void mtsStateTable::Start(void) {
    Tic = Clock_t::now();

    // Since IndexReader and IndexWriter are initialized to 0,
    // the first period will be 0
    mtsGenericObjectProxy<Clock_t::time_point> previous_tic;
    StateVector[TicId]->Get(IndexReader, previous_tic);
    if (previous_tic.Data != Clock_t::time_point::min()) {
        Period = Tic.Data - previous_tic.Data;
    } else {
        Period = Clock_t::duration::zero();
    }

    // update "started" status
    mStarted = true;
}


void mtsStateTable::StartIfAutomatic(void) {
    if (AutomaticAdvanceFlag) {
        Start();
    }
}


void mtsStateTable::Advance(void) {
    // newIndexWriter is the next row of the State Table.  Note that this
    // also corresponds to the row with the oldest data.
    size_t newIndexWriter = (IndexWriter + 1) % HistoryLength;

    // Update SumOfPeriods (add newest and subtract oldest)
    SumOfPeriods += durationToSeconds(Clock_t::duration{Period});
    // If the table is full (all entries valid), subtract the oldest one
    if (Ticks[IndexWriter] == (Ticks[newIndexWriter] + HistoryLength - 1)) {
        mtsGenericObjectProxy<Clock_t::duration> oldPeriod;
        StateVector[PeriodId]->Get(newIndexWriter, oldPeriod);
        SumOfPeriods -= durationToSeconds(oldPeriod.Data);
        AveragePeriod = SumOfPeriods / (HistoryLength-1);
    }
    else if (Ticks[IndexWriter] > 0) {
        AveragePeriod = SumOfPeriods / Ticks[IndexWriter];
    }

    /* If for all cases, IndexReader is behind IndexWriter, we don't
    need critical sections. This is based on the assumption that
    there is only one Writer that has access to Advance method and
    this is the only place where IndexReader is modified.  Oh ya!
    another assumption, we don't have a buffer of size less than 3.
    */

    /* So far IndexReader < IndexWriter.
    The following block doesn't modify IndexReader,
    so the above condition still holds.
    */
    const size_t tmpIndex = IndexWriter;

    // Write data in the state table from the different state data objects.
    // Note that we start at TicId, which should correspond to the second
    // element in the array (after Toc).
    const double timestamp = getTimestamp(Tic.Data);
    for (size_t i = TicId; i < StateVector.size(); i++) {
        if (StateVectorElements[i]) {
            StateVectorElements[i]->SetTimestampIfAutomatic(timestamp);
            Write(static_cast<mtsStateDataId>(i), *(StateVectorElements[i]));
        }
    }

    // data collection, test if we are currently collecting
    if (!this->DataCollection.Collecting) {
        // check if a start time is set and has arrived
        if ((this->DataCollection.StartTime.has_value())
            && (Tic.Data >= this->DataCollection.StartTime)) {
            this->Logger()->debug("Advance: data collection started at {}", timestamp);
            // send collection started event
            this->DataCollection.CollectionStarted();
            // reset start time
            this->DataCollection.StartTime = std::nullopt;
            this->DataCollection.BatchRange.First = this->GetIndexReader();
            this->DataCollection.BatchCounter = 0;
            this->DataCollection.Collecting = true;
            // reset counter for event
            this->DataCollection.CounterForEvent = 0;
            this->DataCollection.TimeOfLastProgressEvent = Tic.Data;
        }
    }
    // are we collecting?
    if (this->DataCollection.Collecting) {
        // check if a stop time is set and has arrived
        if ((this->DataCollection.StopTime.has_value())
            && (Tic.Data >= this->DataCollection.StopTime)) {
            this->Logger()->debug("Advance: data collection stopped at {}", timestamp);
            // reset start time
            this->DataCollection.StopTime = std::nullopt;
            this->DataCollection.BatchRange.Last = this->GetIndexReader();
            // request data actual for range collection
            this->DataCollection.BatchRange.SetTimestamp(timestamp);
            this->DataCollection.BatchReady(this->DataCollection.BatchRange);
            // send collection stopped event
            this->DataCollection.CollectionStopped(this->DataCollection.CounterForEvent);
            this->DataCollection.CounterForEvent = 0;
            // stop collecting
            this->DataCollection.Collecting = false;
        } else {
            // still collecting
            this->DataCollection.BatchCounter++;
            this->DataCollection.CounterForEvent++;
            // check if we have collected enough element for actual collection
            if (this->DataCollection.BatchCounter >= this->DataCollection.BatchSize) {
                this->Logger()->debug("Advance: {} element(s) available for data collection",
                                      this->DataCollection.BatchCounter);
                this->DataCollection.BatchRange.Last = this->GetIndexReader();
                // request data actual for range collection
                this->DataCollection.BatchRange.SetTimestamp(timestamp);
                this->DataCollection.BatchReady(this->DataCollection.BatchRange);
                this->DataCollection.BatchCounter = 0;
                this->DataCollection.BatchRange.First = this->GetIndexWriter();
            }
            // check if we have spent enough time for a progress event
            if ((Tic.Data - this->DataCollection.TimeOfLastProgressEvent) >= this->DataCollection.TimeIntervalForProgressEvent) {
                this->DataCollection.Progress(this->DataCollection.CounterForEvent);
                this->DataCollection.CounterForEvent = 0;
                this->DataCollection.TimeOfLastProgressEvent = Tic.Data;
            }
        }
    }

    // Get the Toc value and write it to the state table.
    Toc = Clock_t::now(); // in seconds

    // Update Period Statistics (last time interval, current compute time)
    PeriodStats.Update(durationToSeconds(Period.Data), durationToSeconds(Toc.Data - Tic.Data));

    Write(TocId, Toc);
    // now increment the IndexWriter and set its Tick value
    IndexWriter = newIndexWriter;
    Ticks[IndexWriter] = Ticks[tmpIndex] + 1;
    // move index reader to recently written data
    IndexReader = tmpIndex;

    // compute index delayed, ideally a valid index
    if (IndexReader > Delay) {
        IndexDelayed = IndexReader - Delay;
    }

    // update "started" status
    mStarted = false;
}


void mtsStateTable::AdvanceIfAutomatic(void) {
    if (this->AutomaticAdvanceFlag) {
        this->Advance();
    }
}


bool mtsStateTable::ReplayAdvance(void)
{
    IndexReader++;
    if (IndexReader > HistoryLength) {
        IndexReader = 0;
        return false;
    }
    return true;
}


void mtsStateTable::Cleanup(void) {
    this->Logger()->debug("Cleanup: state table \"{}\"", this->Name);
    if (this->DataCollection.Collecting) {
        this->Logger()->error("Cleanup: data collection for state table \"{}\" has not been stopped. It is possible that the state collector will look for this state table after it has been deleted.",
                              this->Name);
    }
}


std::string mtsStateTable::HumanReadable(void) const
{
    std::ostringstream outputStream;
    outputStream << "State Table: " << this->GetName() << std::endl;
    size_t i;
    outputStream << "Ticks : ";
    for (i = 0; i < StateVector.size() - 1; i++) {
        if (!StateVectorDataNames[i].empty())
            outputStream << "[" << i << "]"
                         << StateVectorDataNames[i].c_str() << " : ";
    }
    outputStream << "[" << i << "]"
                 << StateVectorDataNames[i].c_str() << std::endl;
    return outputStream.str();
}


void mtsStateTable::Debug(std::ostream & out, unsigned int * listColumn, unsigned int number) const {
    unsigned int i, j;

    for (i = 0; i < number; i++) {
        if (!StateVectorDataNames[listColumn[i]].empty()) {
            out << "["
                << listColumn[i] << "]" <<
                StateVectorDataNames[listColumn[i]].c_str() << " : ";
        }
    }
    out << std::endl;

    for (i = 0; i < HistoryLength; i++) {
        out << i << " ";
        out << Ticks[i] << " ";
        for (j = 0; j < number; j++) {
            if (listColumn[j] < StateVector.size() && StateVector[listColumn[j]]) {
                out << " [" << listColumn[j] << "] "
                    <<(*StateVector[listColumn[j]])[i] << " : ";
            }
        }
        if (i == IndexReader) {
            out << "<-- Index for Reader";
        }
        if (i == IndexWriter) {
            out << "<== Index for Writer";
        }
        out << std::endl;
    }
}

// This method is to dump the state data table in the csv format, allowing easy import into matlab.
// Assumes that individual columns are also printed in csv format.

// By default print all rows, if nonZeroOnly == true then print only those rows which have a nonzero Ticks
// value i.e, those rows that have been written to at least once.
void mtsStateTable::CSVWrite(std::ostream& out, bool nonZeroOnly) {
    unsigned int i;
    for (i = 0; i < HistoryLength; i++) {
        bool toSave = true;
        if (nonZeroOnly && Ticks[i] ==0) toSave = false;
        if (toSave) {
            out << i << " " << Ticks[i] << " ";
            for (unsigned int j = 0; j < StateVector.size(); j++)  {
                if (StateVector[j]) {
                    out << (*StateVector[j])[i] << " ";
                }
            }
            out << std::endl;
        }
    }
}

void mtsStateTable::CSVWrite(std::ostream& out, unsigned int *listColumn, unsigned int number, bool nonZeroOnly) {
    unsigned int i, j;

    for (i = 0; i < HistoryLength; i++) {
        bool toSave = true;
        if (nonZeroOnly && Ticks[i] ==0) toSave = false;
        if (toSave) {
            out << i << " " << Ticks[i] << " ";
            for (j = 0; j < number; j++) {
                if (listColumn[j] < StateVector.size() && StateVector[listColumn[j]]) {
                    out << (*StateVector[listColumn[j]])[i] << " ";
                }
            }
            out << std::endl;
        }
    }
}

void mtsStateTable::CSVWrite(std::ostream& out, mtsGenericObject ** listColumn, unsigned int number, bool nonZeroOnly)
{
    unsigned int *listColumnId = new unsigned int[number];
    for (unsigned int i = 0; i < number; i++) {
        listColumnId[i] = static_cast<unsigned int>(StateVectorElements.size());  // init to invalid value
        for (unsigned int j = 0; j < StateVectorElements.size(); j++) {
            if (StateVectorElements[j] == listColumn[i])
                listColumnId[i] = j;
        }
    }
    CSVWrite(out, listColumnId, number, nonZeroOnly);
    delete [] listColumnId;
}


int mtsStateTable::GetStateVectorID(const std::string & dataName) const
{
    for (size_t i = 0; i < StateVectorDataNames.size(); i++) {
        if (StateVectorDataNames[i] == dataName) {
            return static_cast<int>(i);
        }
    }
    return -1;
}


void mtsStateTable::DataCollectionStart(const mtsDouble & delay)
{
    this->Logger()->debug("DataCollectionStart: received request to start data collection in {} seconds", delay.Data);
    const auto startTime = Clock_t::now() + durationFromSeconds<Clock_t>(delay);
    if (!DataCollection.Collecting) {
        if (!DataCollection.StartTime) {
            this->Logger()->debug("DataCollectionStart: data collection scheduled to start at {} for state table \"{}\"",
                                  durationToSeconds(startTime.time_since_epoch()), GetName());
            DataCollection.StartTime = startTime;
        } else {
            if (DataCollection.StartTime > startTime) {
                this->Logger()->debug("DataCollectionStart: data collection scheduled to start at {} (moved forward) for state table \"{}\"",
                                      durationToSeconds(startTime.time_since_epoch()), GetName());
                DataCollection.StartTime = startTime;
            } else {
                this->Logger()->warn("DataCollectionStart: received a new request to start data collection after previous request, ignored");
            }
        }
    } else {
        if (!DataCollection.StopTime) {
            this->Logger()->warn("DataCollectionStart: received request to start collection while still set to collect, ignored");
        } else {
            if (startTime <= DataCollection.StartTime) { // TODO BB: should this be startTime <= DataCollection.StopTime?
                this->Logger()->warn("DataCollectionStart: received request to start collection before next scheduled stop, ignored");
            } else {
                this->Logger()->debug("DataCollectionStart: data collection scheduled to start at {} (after a scheduled stop) for state table \"{}\"",
                                      durationToSeconds(startTime.time_since_epoch()), GetName());
                DataCollection.StartTime = startTime;
            }
        }
    }
}


void mtsStateTable::DataCollectionStop(const mtsDouble & delay)
{
    this->Logger()->debug("DataCollectionStop: received request to stop data collection in {} seconds for state table \"{}\"",
                          delay.Data, this->GetName());
    const auto stopTime = Clock_t::now() + durationFromSeconds<Clock_t>(delay);
    if (DataCollection.StopTime.has_value()) {
        this->Logger()->debug("DataCollectionStop: data collection scheduled to stop at {} for state table \"{}\"",
                              durationToSeconds(stopTime.time_since_epoch()), GetName());
        DataCollection.StopTime = stopTime;
    } else {
        if (DataCollection.StopTime < stopTime) {
            this->Logger()->debug("DataCollectionStop: data collection scheduled to stop at {} (moved back) for state table \"{}\"",
                                  durationToSeconds(stopTime.time_since_epoch()), GetName());
            DataCollection.StopTime = stopTime;
        } else {
            this->Logger()->warn("DataCollectionStop: received a new request to stop data collection before previous request, ignored");
        }
    }
}
