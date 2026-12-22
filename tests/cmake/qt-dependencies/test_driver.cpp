// SPDX-License-Identifier: MIT OR LicenseRef-CISST

#include <cppunit/TestFixture.h>
#include <cppunit/extensions/HelperMacros.h>
#include <cisstCommon/cmnLog.h>

class DummyCisstTest : public CppUnit::TestFixture {
    CPPUNIT_TEST_SUITE(DummyCisstTest);
    CPPUNIT_TEST(TestLogger);
    CPPUNIT_TEST_SUITE_END();

public:
    void TestLogger(void) {
        cmnLog::SetLevel(spdlog::level::debug);
        CPPUNIT_ASSERT(true);
    }
};

CPPUNIT_TEST_SUITE_REGISTRATION(DummyCisstTest);
