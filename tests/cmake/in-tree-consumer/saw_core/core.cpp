// SPDX-License-Identifier: MIT OR LicenseRef-CISST

#include <cisstCommon/cmnLogger.h>
#include <cisstVector/vctFixedSizeVectorTypes.h>

int sawCoreSmoke(void) {
    cmnLogger::SetMask(CMN_LOG_ALLOW_ALL);
    vct3 v(1.0, 2.0, 3.0);
    return static_cast<int>(v.SumOfElements());
}
