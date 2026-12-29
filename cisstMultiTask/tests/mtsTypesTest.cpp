// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2020-06-25
//
// Copyright (c) 2020-2026 Johns Hopkins University

#include <cisstCommon/cmnUnits.h>
#include <cisstMultiTask/mtsSerializer.h>
#include <cisstMultiTask/mtsDeSerializer.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstMultiTask/mtsTaskFromCallback.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>
#include <cisstMultiTask/mtsInterfaceRequired.h>

#include "mtsTypesTest.h"

#include <memory>
#include <sstream>

// Registration and component APIs must not acquire data operations again.
template <typename T, typename = void>
struct HasBinarySerialization : std::false_type {};
template <typename T>
struct HasBinarySerialization<T, std::void_t<decltype(&T::SerializeBinary)>> : std::true_type {};
static_assert(!HasBinarySerialization<cmnRegisteredObject>::value);
static_assert(!HasBinarySerialization<mtsComponent>::value);
static_assert(HasBinarySerialization<mtsGenericObject>::value);

class mtsTypesRegisteredOnly: public cmnRegisteredObject {
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION);
public:
    inline static int LiveInstances = 0;
    mtsTypesRegisteredOnly() { ++LiveInstances; }
    mtsTypesRegisteredOnly(const mtsTypesRegisteredOnly &) { ++LiveInstances; }
    ~mtsTypesRegisteredOnly() override { --LiveInstances; }
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsTypesRegisteredOnly);
CMN_IMPLEMENT_SERVICES(mtsTypesRegisteredOnly);

class mtsTypesConstructorData: public mtsStdString {
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION);
public:
    void SerializeTextJSON(Json::Value & value) const override { value = GetData(); }
    void DeSerializeTextJSON(const Json::Value & value) override {
        if (!value.isString()) { throw std::runtime_error("Expected a component name"); }
        GetData() = value.asString();
    }
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsTypesConstructorData);
CMN_IMPLEMENT_SERVICES(mtsTypesConstructorData);

class mtsTypesDataComponent: public mtsComponent {
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG);
public:
    explicit mtsTypesDataComponent(const mtsTypesConstructorData & arg): mtsComponent(arg.GetData()) {}
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsTypesDataComponent);
CMN_IMPLEMENT_SERVICES_INTERNAL(mtsTypesDataComponent, mtsComponent::ClassServices(), mtsTypesConstructorData);

class mtsTypesNonDataArgComponent: public mtsComponent {
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG);
public:
    explicit mtsTypesNonDataArgComponent(const mtsTypesRegisteredOnly &): mtsComponent("non-data") {}
};
CMN_DECLARE_SERVICES_INSTANTIATION(mtsTypesNonDataArgComponent);
CMN_IMPLEMENT_SERVICES_INTERNAL(mtsTypesNonDataArgComponent, mtsComponent::ClassServices(), mtsTypesRegisteredOnly);

class mtsTypesTestServer: public mtsTaskFromCallback {
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION);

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
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION);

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
    const mtsGenericObject & object = source;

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
    mtsSerializer writer(binary);
    writer.Serialize(object);
    writer.Serialize(object);
    mtsDeSerializer reader(binary);
    std::unique_ptr<cmnRegisteredObject> copy(reader.DeSerialize());
    const auto * proxy = dynamic_cast<const mtsStdDoubleVecProxy *>(copy.get());
    CPPUNIT_ASSERT(proxy);
    CPPUNIT_ASSERT(proxy->GetData() == values);
    CPPUNIT_ASSERT_EQUAL(source.Valid(), proxy->Valid());
    CPPUNIT_ASSERT_EQUAL(source.AutomaticTimestamp(), proxy->AutomaticTimestamp());
    restored.GetData().clear();
    reader.DeSerialize(restored);
    CPPUNIT_ASSERT(restored.GetData() == values);
}

void mtsTypesTest::TestRegisteredFactory(void)
{
    CPPUNIT_ASSERT_EQUAL(0, mtsTypesRegisteredOnly::LiveInstances);
    {
        std::unique_ptr<cmnRegisteredObject> object(cmnClassRegister::Create("mtsTypesRegisteredOnly"));
        CPPUNIT_ASSERT(dynamic_cast<mtsTypesRegisteredOnly *>(object.get()));
        CPPUNIT_ASSERT_EQUAL(std::string("mtsTypesRegisteredOnly"), object->HumanReadable());
        CPPUNIT_ASSERT(object->Logger());
        CPPUNIT_ASSERT_EQUAL(1, mtsTypesRegisteredOnly::LiveInstances);
    }
    CPPUNIT_ASSERT_EQUAL(0, mtsTypesRegisteredOnly::LiveInstances);
    std::unique_ptr<cmnRegisteredObject> data(mtsInt::ClassServices()->Create());
    CPPUNIT_ASSERT(dynamic_cast<mtsGenericObject *>(data.get()));
}

void mtsTypesTest::TestReconstruction(void)
{
    mtsInt source(42), destination(7);
    source.SetTimestamp(8.5);
    source.SetValid(true);
    source.SetAutomaticTimestamp(false);
    const auto * address = &destination;
    CPPUNIT_ASSERT(destination.ReconstructFrom(source));
    CPPUNIT_ASSERT(address == &destination);
    CPPUNIT_ASSERT_EQUAL(source.GetData(), destination.GetData());
    CPPUNIT_ASSERT_EQUAL(source.Timestamp(), destination.Timestamp());
    CPPUNIT_ASSERT_EQUAL(source.Valid(), destination.Valid());
    CPPUNIT_ASSERT_EQUAL(source.AutomaticTimestamp(), destination.AutomaticTimestamp());
    CPPUNIT_ASSERT(destination.ReconstructFrom(destination));
    mtsDouble wrongType(2.0);
    CPPUNIT_ASSERT(!destination.ReconstructFrom(wrongType));
    CPPUNIT_ASSERT_EQUAL(42, destination.GetData());
}

void mtsTypesTest::TestSerializationBoundaries(void)
{
    mtsInt source(42), restored;
    std::stringstream stream;
    mtsSerializer writer(stream);
    writer.Serialize(source);

    // Build the original wire layout independently of the serializer.
    std::stringstream expected;
    using TypeId = mtsSerializer::TypeId;
    const TypeId id = reinterpret_cast<TypeId>(source.Services());
    cmnData<TypeId>::SerializeBinary(0, expected);
    cmnData<std::string>::SerializeBinary(source.Services()->GetName(), expected);
    cmnData<TypeId>::SerializeBinary(id, expected);
    cmnData<TypeId>::SerializeBinary(id, expected);
    source.SerializeBinary(expected);
    CPPUNIT_ASSERT_EQUAL(expected.str(), stream.str());

    writer.Reset();
    CPPUNIT_ASSERT(!writer.ServicesSerialized(source.Services()));
    writer.Serialize(source);
    mtsDeSerializer reader(stream);
    reader.DeSerialize(restored);
    CPPUNIT_ASSERT_EQUAL(42, restored.GetData());
    reader.Reset();
    reader.DeSerialize(restored);
    CPPUNIT_ASSERT_EQUAL(42, restored.GetData());

    std::stringstream metadata;
    mtsSerializer metadataWriter(metadata);
    metadataWriter.Serialize(source, false);
    mtsDeSerializer metadataReader(metadata);
    CPPUNIT_ASSERT(metadataReader.DeSerialize(false) == nullptr); // services entry
    std::unique_ptr<mtsGenericObject> prototype(metadataReader.DeSerialize(false));
    CPPUNIT_ASSERT(dynamic_cast<mtsInt *>(prototype.get()));

    // A factory entry can be valid without representing serializable data.
    std::stringstream nonData;
    mtsSerializer nonDataWriter(nonData);
    nonDataWriter.SerializeServices(mtsTypesRegisteredOnly::ClassServices());
    cmnData<TypeId>::SerializeBinary(reinterpret_cast<TypeId>(mtsTypesRegisteredOnly::ClassServices()), nonData);
    mtsDeSerializer nonDataReader(nonData);
    CPPUNIT_ASSERT_THROW(nonDataReader.DeSerialize(), std::runtime_error);
    CPPUNIT_ASSERT_EQUAL(0, mtsTypesRegisteredOnly::LiveInstances);
}

void mtsTypesTest::TestComponentConstruction(void)
{
    struct Cleanup { ~Cleanup() { mtsManagerLocal::DeleteInstance(); } } cleanup;
    auto * manager = mtsManagerLocal::GetInstance();
    mtsTypesConstructorData argument;
    argument.GetData() = "binary-component";
    std::unique_ptr<mtsComponent> binary(manager->CreateComponentDynamically("mtsTypesDataComponent", argument));
    CPPUNIT_ASSERT(binary);
    CPPUNIT_ASSERT_EQUAL(argument.GetData(), binary->GetName());
    CPPUNIT_ASSERT(dynamic_cast<mtsGenericObject *>(static_cast<cmnRegisteredObject *>(binary.get())) == nullptr);

    std::unique_ptr<mtsComponent> text(manager->CreateComponentDynamically("mtsTypesDataComponent", "text-component", ""));
    CPPUNIT_ASSERT(text);
    CPPUNIT_ASSERT_EQUAL(std::string("text-component"), text->GetName());

    Json::Value name("json-component");
    Json::Value encoded;
    argument.GetData() = name.asString();
    argument.SerializeTextJSON(encoded);
    CPPUNIT_ASSERT(encoded == name);
    std::unique_ptr<mtsComponent> json(manager->CreateComponentDynamicallyJSON("", "mtsTypesDataComponent", "\"json-component\""));
    CPPUNIT_ASSERT(json);
    CPPUNIT_ASSERT_EQUAL(std::string("json-component"), json->GetName());
    CPPUNIT_ASSERT(manager->CreateComponentDynamicallyJSON("", "mtsTypesDataComponent", "{}") == nullptr);
    CPPUNIT_ASSERT(manager->CreateComponentDynamicallyJSON("", "mtsTypesNonDataArgComponent", "{}") == nullptr);
    CPPUNIT_ASSERT(manager->CreateComponentDynamically("mtsTypesNonDataArgComponent", "invalid", "") == nullptr);
    CPPUNIT_ASSERT_EQUAL(0, mtsTypesRegisteredOnly::LiveInstances);
}
