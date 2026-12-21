// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2020-06-25
//
// Copyright (c) 2020-2026 Johns Hopkins University

#include <cisstCommon/cmnUnits.h>
#include <cisstMultiTask/mtsTaskFromCallback.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>

#include "mtsTypesTest.h"

#include <memory>
#include <sstream>

class mtsTypesTestServer: public mtsTaskFromCallback {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_ALL);

public:
    inline mtsTypesTestServer(const std::string & name = "server"):
        mtsTaskFromCallback(name, 50)
    {
        StateTable.AddData(mInt, "int");
        StateTable.AddData(mDouble, "double");
        StateTable.AddData(mStdString, "std::string");
        StateTable.AddData(mBool, "bool");
        mProvided = AddInterfaceProvided("provided");
        mIntCommandRead =
            mProvided->AddCommandReadState(StateTable, mInt, "ReadInt");
        mDoubleCommandRead =
            mProvided->AddCommandReadState(StateTable, mDouble, "ReadDouble");
        mStdStringCommandRead =
            mProvided->AddCommandReadState(StateTable, mStdString, "ReadStdString");
        mBoolCommandRead =
            mProvided->AddCommandReadState(StateTable, mBool, "ReadBool");
    }

    inline ~mtsTypesTestServer() {}

    // implementation of four methods that are pure virtual in mtsTask
    inline void Configure(const std::string &) override {}
    inline void Startup(void) override {}
    inline void Run(void) override {}
    inline void Cleanup(void) override {}

    // public for testing
    int mInt;
    double mDouble;
    std::string mStdString;
    bool mBool;

    mtsCommandRead * mIntCommandRead, * mDoubleCommandRead, * mStdStringCommandRead, * mBoolCommandRead;
    mtsInterfaceProvided * mProvided;
    mtsStateTable * GetStateTable(void) {
        return &StateTable;
    }
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsTypesTestServer);
CMN_IMPLEMENT_SERVICES(mtsTypesTestServer);

class mtsTypesTestClient: public mtsTaskFromCallback {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_ALL);

public:
    inline mtsTypesTestClient(const std::string & name = "client"):
        mtsTaskFromCallback(name, 50)
    {
        mRequired = AddInterfaceRequired("required");
    }

    inline ~mtsTypesTestClient() {}

    // implementation of four methods that are pure virtual in mtsTask
    inline void Configure(const std::string &) override {}
    inline void Startup(void) override {}
    inline void Run(void) override {}
    inline void Cleanup(void) override {}

    // public for testing
    mtsInterfaceRequired * mRequired;
    mtsFunctionRead mReadInt, mReadDouble, mReadStdString, mReadBool;
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsTypesTestClient);
CMN_IMPLEMENT_SERVICES(mtsTypesTestClient);

void mtsTypesTest::setUp(void)
{
    mServer = new mtsTypesTestServer();
    mClient = new mtsTypesTestClient();
}

void mtsTypesTest::tearDown(void)
{

}

void mtsTypesTest::TestSetup(void)
{
    CPPUNIT_ASSERT(mServer);
    CPPUNIT_ASSERT(mServer->mProvided);
    CPPUNIT_ASSERT(mServer->mIntCommandRead);
    CPPUNIT_ASSERT(mServer->mDoubleCommandRead);
    CPPUNIT_ASSERT(mServer->mStdStringCommandRead);
    CPPUNIT_ASSERT(mServer->mBoolCommandRead);

    CPPUNIT_ASSERT(mClient);
    CPPUNIT_ASSERT(mClient->mRequired);
}

void mtsTypesTest::TestInt(void)
{
    CPPUNIT_ASSERT(mServer->GetStateTable()->GetAccessorByName("int"));
}

void mtsTypesTest::TestDouble(void)
{
    CPPUNIT_ASSERT(mServer->GetStateTable()->GetAccessorByName("double"));
}

void mtsTypesTest::TestStdString(void)
{
    CPPUNIT_ASSERT(mServer->GetStateTable()->GetAccessorByName("std::string"));
}

void mtsTypesTest::TestBool(void)
{
    CPPUNIT_ASSERT(mServer->GetStateTable()->GetAccessorByName("bool"));
}

CPPUNIT_TEST_SUITE_REGISTRATION(mtsTypesTest);

void mtsTypesTest::TestSerialization(void)
{
    stdDoubleVec values{1.5, 2.5};
    mtsGenericObjectProxyRef<stdDoubleVec> source(values);
    source.SetTimestamp(3.5);
    source.SetAutomaticTimestamp(false);
    source.SetValid(true);
    const cmnGenericObject & object = source;

    std::ostringstream readable;
    readable << object;
    CPPUNIT_ASSERT_EQUAL(object.HumanReadable(), readable.str());

    std::stringstream text;
    object.SerializeText(text);
    CPPUNIT_ASSERT_EQUAL(std::string("3.5,0,1,2,1.5,2.5"), text.str());
    CPPUNIT_ASSERT_EQUAL(std::string("Timestamp,AutomaticTimestamp,Valid,Data.size,Data[0],Data[1]"),
                         object.SerializeDescription());
    CPPUNIT_ASSERT_EQUAL(std::string("v.Timestamp;v.AutomaticTimestamp;v.Valid;v.Data.size;v.Data[0];v.Data[1]"),
                         object.SerializeDescription(';', "v"));
    mtsStdDoubleVecProxy restored;
    restored.DeSerializeText(text);
    CPPUNIT_ASSERT(restored.GetData() == values);
    CPPUNIT_ASSERT_EQUAL(source.Timestamp(), restored.Timestamp());

    std::stringstream binary;
    cmnSerializer writer(binary);
    writer.Serialize(object);
    writer.Serialize(object);
    cmnDeSerializer reader(binary);
    std::unique_ptr<cmnGenericObject> copy(reader.DeSerialize());
    const auto * proxy = dynamic_cast<const mtsStdDoubleVecProxy *>(copy.get());
    CPPUNIT_ASSERT(proxy);
    CPPUNIT_ASSERT(proxy->GetData() == values);
    CPPUNIT_ASSERT_EQUAL(source.Valid(), proxy->Valid());
    CPPUNIT_ASSERT_EQUAL(source.AutomaticTimestamp(), proxy->AutomaticTimestamp());
    restored.GetData().clear();
    reader.DeSerialize(restored);
    CPPUNIT_ASSERT(restored.GetData() == values);
}
