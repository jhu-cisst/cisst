// SPDX-License-Identifier: MIT OR LicenseRef-CISST

#include <cisstCommon/cmnLogger.h>
#include <cisstParameterTypes/prmPositionCartesianGet.h>

int sawCoreSmoke(void) {
    cmnLogger::SetMask(CMN_LOG_ALLOW_ALL);
    const prmPositionCartesianGet position;
    return position.Valid() ? 1 : 0;
}
