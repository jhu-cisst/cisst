// SPDX-License-Identifier: MIT OR LicenseRef-CISST

#include <cisstCommon/cmnLog.h>
#include <cisstParameterTypes/prmPositionCartesianGet.h>

int sawCoreSmoke(void) {
    cmnLog::SetLevel(spdlog::level::debug);
    const prmPositionCartesianGet position;
    return position.Valid() ? 1 : 0;
}
