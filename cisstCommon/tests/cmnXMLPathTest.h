// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2011-05-26
//
// Copyright (c) 2011-2012 Johns Hopkins University

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <cisstCommon/cmnXMLPath.h>

class cmnXMLPathTest: public CppUnit::TestFixture
{
    CPPUNIT_TEST_SUITE(cmnXMLPathTest);
    {
        CPPUNIT_TEST(TestReadExistingFile);
        CPPUNIT_TEST(TestCopyReadExistingFile);
        CPPUNIT_TEST(TestWrite);
    }
    CPPUNIT_TEST_SUITE_END();

 public:
    void setUp(void);

    void tearDown(void);

    /*! Test read existing file */
    void TestReadExistingFile(void);

    /*! Test read existing file copy */
    void TestCopyReadExistingFile(void);

    /*! Test read existing file and modify */
    void TestWrite(void);

protected:
    void TestExistingFile1(cmnXMLPath & xmlPath, const std::string & schemaFile);
    void TestModifiedFile1(cmnXMLPath & xmlPath, const std::string & schemaFile);
};


CPPUNIT_TEST_SUITE_REGISTRATION(cmnXMLPathTest);

