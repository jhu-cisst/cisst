// SPDX-License-Identifier: MIT OR LicenseRef-CISST

#include <cisstParameterTypes/prmForceCartesianSet.h>
#include <cppunit/extensions/HelperMacros.h>
#include <algorithm>
#include <sstream>

class prmForceCartesianSetTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(prmForceCartesianSetTest);
    CPPUNIT_TEST(TestSerialization);
    CPPUNIT_TEST_SUITE_END();

public:
    void TestSerialization()
    {
        prmForceCartesianSet source;
        source.SetBaseParameter(WAIT_FINISH, true, 1.25, false, true, false);
        source.Force()[2] = 3.5;
        source.Mask()[4] = false;

        std::stringstream text;
        source.SerializeText(text);
        const auto row = text.str();
        const auto header = source.SerializeDescription();
        CPPUNIT_ASSERT(header.find(",BlockingFlag,BlendingFactor,TimeLimit,") != std::string::npos);
        CPPUNIT_ASSERT_EQUAL(std::count(header.begin(), header.end(), ','),
                             std::count(row.begin(), row.end(), ','));
        prmForceCartesianSet parsed;
        parsed.DeSerializeText(text);

        std::stringstream binary;
        source.SerializeBinary(binary);
        const cmnDataFormat format;
        prmForceCartesianSet restored;
        restored.DeSerializeBinary(binary, format, format);

        for (const auto * copy : {&parsed, &restored}) {
            CPPUNIT_ASSERT(copy->BlockingFlag() == WAIT_FINISH);
            CPPUNIT_ASSERT(copy->BlendingFactor());
            CPPUNIT_ASSERT_EQUAL(1.25, copy->TimeLimit());
            CPPUNIT_ASSERT(!copy->IsPreemptable());
            CPPUNIT_ASSERT(copy->Force() == source.Force());
            CPPUNIT_ASSERT((copy->Mask() == source.Mask()).all());
        }
    }
};

CPPUNIT_TEST_SUITE_REGISTRATION(prmForceCartesianSetTest);
