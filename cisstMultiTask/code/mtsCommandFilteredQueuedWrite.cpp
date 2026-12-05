// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
//
// Copyright (c) 2005-2014 Johns Hopkins University

#include <cisstMultiTask/mtsCommandFilteredQueuedWrite.h>
#include <cisstMultiTask/mtsCommandQualifiedRead.h>

mtsCommandFilteredQueuedWrite::mtsCommandFilteredQueuedWrite(mtsCommandQualifiedRead * actualFilter,
                                                             mtsCommandWriteBase * actualCommand):
    BaseType(0, actualCommand, 0), ActualFilter(actualFilter)
{
    // PK: is there a better way to do this?
    if (actualFilter) {
        FilterOutput = dynamic_cast<mtsGenericObject *>(actualFilter->GetArgument2Prototype()->Services()->Create());
    }
}


mtsCommandFilteredQueuedWrite::mtsCommandFilteredQueuedWrite(mtsMailBox * mailBox,
                                                             mtsCommandQualifiedRead * actualFilter,
                                                             mtsCommandWriteBase * actualCommand, size_t size):
    BaseType(mailBox, actualCommand, size),
    ActualFilter(actualFilter)
{
    // PK: is there a better way to do this?
    if (actualFilter) {
        FilterOutput = dynamic_cast<mtsGenericObject *>(actualFilter->GetArgument2Prototype()->Services()->Create());
    }
}


// ArgumentsQueue destructor should get called
mtsCommandFilteredQueuedWrite::~mtsCommandFilteredQueuedWrite()
{
    if (FilterOutput) {
        delete FilterOutput;
    }
}


mtsCommandFilteredQueuedWrite * mtsCommandFilteredQueuedWrite::Clone(mtsMailBox * mailBox,
                                                                     size_t size) const
{
    return new mtsCommandFilteredQueuedWrite(mailBox, this->ActualFilter, this->ActualCommand, size);
}


const mtsGenericObject * mtsCommandFilteredQueuedWrite::GetArgumentPrototype(void) const
{
    return this->ActualFilter->GetArgument1Prototype();
}


mtsExecutionResult mtsCommandFilteredQueuedWrite::Execute(const mtsGenericObject & argument, mtsBlockingType blocking,
                                                          mtsCommandWriteBase *finishedEventHandler)
{
    if (this->IsEnabled()) {
        // First, call the filter (qualified read)
        mtsExecutionResult result = ActualFilter->Execute(argument, *FilterOutput);
        if (!result.IsOK()) {
            return result;
        }
        // Next, queue the write command
        return BaseType::Execute(*FilterOutput, blocking, finishedEventHandler);
    }
    return mtsExecutionResult::COMMAND_DISABLED;
}
