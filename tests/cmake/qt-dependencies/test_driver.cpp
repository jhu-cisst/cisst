// SPDX-License-Identifier: MIT OR LicenseRef-CISST

#include <cppunit/TestFixture.h>
#include <cppunit/extensions/HelperMacros.h>
#include <cisstCommon/cmnLogger.h>

class DummyCisstTest : public CppUnit::TestFixture {
    CPPUNIT_TEST_SUITE(DummyCisstTest);
    CPPUNIT_TEST(TestLogger);
    CPPUNIT_TEST_SUITE_END();

public:
    void TestLogger(void) {
        cmnLogger::SetMask(CMN_LOG_ALLOW_ALL);
        CPPUNIT_ASSERT(true);
    }
};

CPPUNIT_TEST_SUITE_REGISTRATION(DummyCisstTest);
