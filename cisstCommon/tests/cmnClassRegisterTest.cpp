// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2003-07-28
//
// Copyright (c) 2003-2014 Johns Hopkins University

#include "cmnClassRegisterTest.h"
#include "cmnClassRegisterTestStatic.h"
#include "cmnClassRegisterTestDynamic.h"


CMN_IMPLEMENT_SERVICES(TestA);
CMN_IMPLEMENT_SERVICES(TestB);
CMN_IMPLEMENT_SERVICES(TestC);
CMN_IMPLEMENT_SERVICES(TestC2);
CMN_IMPLEMENT_SERVICES_TEMPLATED(TestD12);
CMN_IMPLEMENT_SERVICES_TEMPLATED(TestD34);


void cmnClassRegisterTest::setUp(void)
{
    cmnLog::AddStream(OutputStream, spdlog::level::trace);
}


void cmnClassRegisterTest::tearDown(void)
{
    cmnLog::SetLoggerLevel("TestA", spdlog::level::info);
    cmnLog::SetLevel(spdlog::level::info);
    cmnLog::RemoveStream(OutputStream);
}


void cmnClassRegisterTest::TestRegistration(void) {

    const cmnClassServicesBase* classAServices = 0;
    const cmnClassServicesBase* classBServices = 0;
    const cmnClassServicesBase* classCServices = 0;
    const cmnClassServicesBase* classC1Services = 0;
    const cmnClassServicesBase* classC2Services = 0;
    const cmnClassServicesBase* classD12Services = 0;
    const cmnClassServicesBase* classD34Services = 0;

    classAServices = cmnClassRegister::FindClassServices("TestA");
    CPPUNIT_ASSERT(classAServices);
    CPPUNIT_ASSERT(TestA::ClassServices()->GetName() == "TestA");

    classBServices = cmnClassRegister::FindClassServices("TestB");
    CPPUNIT_ASSERT(classBServices);
    CPPUNIT_ASSERT(TestB::ClassServices()->GetName() == "TestB");

    classCServices = cmnClassRegister::FindClassServices("TestC");
    CPPUNIT_ASSERT(classCServices);
    CPPUNIT_ASSERT(TestC::ClassServices()->GetName() == "TestC");

    /* class TestC1 is not registered */
    classC1Services = cmnClassRegister::FindClassServices("TestC1");
    CPPUNIT_ASSERT(classC1Services == 0);
    /* but the base class is, we should be able to get some
       services */
    TestC1 objectC1;
    CPPUNIT_ASSERT(objectC1.Services()->GetName() == "TestC");

    /* class TestC2 is registered */
    classC2Services = cmnClassRegister::FindClassServices("TestC2");
    CPPUNIT_ASSERT(classC2Services);
    CPPUNIT_ASSERT(TestC2::ClassServices()->GetName() == "TestC2");

    /* class TestD12 is registered */
    classD12Services = cmnClassRegister::FindClassServices("TestD12");
    CPPUNIT_ASSERT(classD12Services);
    CPPUNIT_ASSERT(TestD12::ClassServices()->GetName() == "TestD12");

    /* class TestD34 is registered */
    classD34Services = cmnClassRegister::FindClassServices("TestD34");
    CPPUNIT_ASSERT(classD34Services);
    CPPUNIT_ASSERT(TestD34::ClassServices()->GetName() == "TestD34");
}



void cmnClassRegisterTest::TestRegistrationStaticAllInline(void) {

    const cmnClassServicesBase* staticAllInlineServices = 0;
    staticAllInlineServices = cmnClassRegister::FindClassServices("staticAllInline");
    CPPUNIT_ASSERT(staticAllInlineServices);
    CPPUNIT_ASSERT(staticAllInline::ClassServices()->GetName() == "staticAllInline");
    const staticAllInline staticAllInlineObject;
    CPPUNIT_ASSERT(staticAllInlineObject.Name() == "staticAllInline");
}



void cmnClassRegisterTest::TestRegistrationStaticNoInline(void) {

    const cmnClassServicesBase* staticNoInlineServices = 0;
    staticNoInlineServices = cmnClassRegister::FindClassServices("staticNoInline");
    CPPUNIT_ASSERT(staticNoInlineServices);
    CPPUNIT_ASSERT(staticNoInline::ClassServices()->GetName() == "staticNoInline");
    const staticNoInline staticNoInlineObject;
    CPPUNIT_ASSERT(staticNoInlineObject.Name() == "staticNoInline");
}


#if USE_DYNAMIC_LIB_CLASS_REGISTRATION_TESTS
void cmnClassRegisterTest::TestRegistrationDynamicAllInline(void) {

    const cmnClassServicesBase* dynamicAllInlineServices = 0;
    dynamicAllInlineServices = cmnClassRegister::FindClassServices("dynamicAllInline");
    CPPUNIT_ASSERT(dynamicAllInlineServices);
    CPPUNIT_ASSERT(dynamicAllInline::ClassServices()->GetName() == "dynamicAllInline");
    const dynamicAllInline dynamicAllInlineObject;
    CPPUNIT_ASSERT(dynamicAllInlineObject.Name() == "dynamicAllInline");
}



void cmnClassRegisterTest::TestRegistrationDynamicNoInline(void) {
    const cmnClassServicesBase* dynamicNoInlineServices = 0;
    dynamicNoInlineServices = cmnClassRegister::FindClassServices("dynamicNoInline");
    CPPUNIT_ASSERT(dynamicNoInlineServices);
    CPPUNIT_ASSERT(dynamicNoInline::ClassServices()->GetName() == "dynamicNoInline");
    const dynamicNoInline dynamicNoInlineObject;
    CPPUNIT_ASSERT(dynamicNoInlineObject.Name() == "dynamicNoInline");
}
#endif // USE_DYNAMIC_LIB_CLASS_REGISTRATION_TESTS


void cmnClassRegisterTest::TestLoD(void) {
    const cmnClassServicesBase* classAServices = 0;
    TestA objectA;

    classAServices = cmnClassRegister::FindClassServices("TestA");
    CPPUNIT_ASSERT(classAServices != 0);
    CPPUNIT_ASSERT(classAServices == objectA.ClassServices());
    CPPUNIT_ASSERT(classAServices == TestA::ClassServices());
    CPPUNIT_ASSERT(classAServices == objectA.Services());

    objectA.Logger()->set_level(spdlog::level::trace);
    CPPUNIT_ASSERT_EQUAL(spdlog::level::trace, cmnLog::GetLogger("TestA")->level());

    cmnLog::SetLoggerLevel("TestA", spdlog::level::warn);
    CPPUNIT_ASSERT_EQUAL(spdlog::level::warn, objectA.Logger()->level());

    cmnLog::SetLevel(spdlog::level::err);
    CPPUNIT_ASSERT_EQUAL(spdlog::level::err, cmnLog::GetLevel());
    CPPUNIT_ASSERT_EQUAL(spdlog::level::err, objectA.Logger()->level());

    cmnLog::SetLevel(spdlog::level::info);
}



void cmnClassRegisterTest::TestLog(void) {
    TestA objectA;
    cmnLog::SetLevel(spdlog::level::trace);
    cmnLog::SetLoggerLevel("TestA", spdlog::level::warn);

    OutputStream.str("");
    objectA.Message(spdlog::level::debug);
    // Default "cisst" logger is at trace so Function message logs; TestA logger is at warn so class message is filtered out
    CPPUNIT_ASSERT(OutputStream.str().find("Function TestA:") != std::string::npos);
    CPPUNIT_ASSERT(OutputStream.str().find("[TestA]") == std::string::npos);

    OutputStream.str("");
    objectA.Message(spdlog::level::err);
    CPPUNIT_ASSERT(OutputStream.str().find("Function TestA:") != std::string::npos);
    CPPUNIT_ASSERT(OutputStream.str().find("[TestA]") != std::string::npos);

    cmnLog::SetLevel(spdlog::level::err);
    OutputStream.str("");
    objectA.Message(spdlog::level::warn);
    CPPUNIT_ASSERT_EQUAL(std::string(""), OutputStream.str());
}



void cmnClassRegisterTest::TestDynamicCreation(void) {
    cmnRegisteredObject* objectA = cmnClassRegister::Create("TestA");
    CPPUNIT_ASSERT(objectA == 0);

    cmnRegisteredObject* objectB = cmnClassRegister::Create("TestB");
    CPPUNIT_ASSERT(objectB == 0);

    cmnRegisteredObject* objectC = cmnClassRegister::Create("TestC");
    CPPUNIT_ASSERT(objectC);
    TestC realObjectC;
    CPPUNIT_ASSERT(typeid(*objectC) == typeid(realObjectC));

    /* if the class does not contain the needed macros, we should not be able to create */
    cmnRegisteredObject* objectC1 = cmnClassRegister::Create("TestC1");
    CPPUNIT_ASSERT(objectC1 == 0);

    cmnRegisteredObject* objectC2 = cmnClassRegister::Create("TestC2");
    CPPUNIT_ASSERT(objectC2);
    TestC2 realObjectC2;
    CPPUNIT_ASSERT(typeid(*objectC2) == typeid(realObjectC2));
    CPPUNIT_ASSERT(typeid(*objectC2) != typeid(realObjectC));
    /* test that default constructor has been used */
    TestC2 * createdOjectC2DefaultCtor = dynamic_cast<TestC2 *>(objectC2);
    CPPUNIT_ASSERT(createdOjectC2DefaultCtor != 0);
    CPPUNIT_ASSERT(createdOjectC2DefaultCtor->Size == 2);
    CPPUNIT_ASSERT(createdOjectC2DefaultCtor->Elements[0] == 1.0);
    CPPUNIT_ASSERT(createdOjectC2DefaultCtor->Elements[1] == 2.0);
    /* now test the copy constructor */
    delete[] createdOjectC2DefaultCtor->Elements;
    createdOjectC2DefaultCtor->Size = 3;
    createdOjectC2DefaultCtor->Elements = new double[3];
    createdOjectC2DefaultCtor->Elements[0] = 3;
    createdOjectC2DefaultCtor->Elements[1] = 2;
    createdOjectC2DefaultCtor->Elements[2] = 1;
    cmnRegisteredObject * createdOjectCopyCtor = createdOjectC2DefaultCtor->ClassServices()->Create(*createdOjectC2DefaultCtor);
    CPPUNIT_ASSERT(createdOjectCopyCtor != 0);
    TestC2 * createdOjectC2CopyCtor = dynamic_cast<TestC2 *>(createdOjectCopyCtor);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor != 0);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor->Size == createdOjectC2DefaultCtor->Size);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor->Elements != createdOjectC2DefaultCtor->Elements); // pointer should change
    CPPUNIT_ASSERT(createdOjectC2CopyCtor->Elements[0] == createdOjectC2DefaultCtor->Elements[0]);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor->Elements[1] == createdOjectC2DefaultCtor->Elements[1]);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor->Elements[2] == createdOjectC2DefaultCtor->Elements[2]);

    /* test the copy constructor from an actual object, using the class register */
    createdOjectCopyCtor = cmnClassRegister::Create("TestC2", realObjectC2);
    CPPUNIT_ASSERT(createdOjectCopyCtor != 0);
    createdOjectC2CopyCtor = dynamic_cast<TestC2 *>(createdOjectCopyCtor);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor != 0);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor->Elements != realObjectC2.Elements); // pointer should change

    /* use the placement new to recreate the object */
    /* now test the copy constructor */
    delete[] realObjectC2.Elements;
    realObjectC2.Size = 4;
    realObjectC2.Elements = new double[4];
    realObjectC2.Elements[0] = 4;
    realObjectC2.Elements[1] = 3;
    realObjectC2.Elements[2] = 2;
    realObjectC2.Elements[3] = 1;
    const cmnClassServicesBase * services = createdOjectCopyCtor->Services();
    services->Create(createdOjectCopyCtor, realObjectC2);
    createdOjectC2CopyCtor = dynamic_cast<TestC2 *>(createdOjectCopyCtor);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor != 0);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor->Elements != realObjectC2.Elements); // pointer should change
    CPPUNIT_ASSERT(createdOjectC2CopyCtor->Size == realObjectC2.Size);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor->Elements[0] == realObjectC2.Elements[0]);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor->Elements[1] == realObjectC2.Elements[1]);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor->Elements[2] == realObjectC2.Elements[2]);
    CPPUNIT_ASSERT(createdOjectC2CopyCtor->Elements[3] == realObjectC2.Elements[3]);

    /* try to delete the object using the class register */
    cmnRegisteredObject * pointer = createdOjectCopyCtor;
    services->Delete(createdOjectCopyCtor);
    CPPUNIT_ASSERT(pointer == createdOjectCopyCtor);
    CPPUNIT_ASSERT(typeid(*pointer) == typeid(*createdOjectCopyCtor));

    /* test the copy constructor with another type */
    createdOjectCopyCtor = createdOjectC2DefaultCtor->ClassServices()->Create(*objectC);
    CPPUNIT_ASSERT(createdOjectCopyCtor == 0);

    /* test dynamic creation of templated type */
    cmnRegisteredObject* objectD34 = cmnClassRegister::Create("TestD34");
    CPPUNIT_ASSERT(objectD34);
    TestD34 realObjectD34a;
    CPPUNIT_ASSERT(typeid(*objectD34) == typeid(realObjectD34a));
    TestD<3, 4> realObjectD34b;
    CPPUNIT_ASSERT(typeid(*objectD34) == typeid(realObjectD34b));
}


void cmnClassRegisterTest::TestIterators(void)
{
    bool foundA = false;
    bool foundB = false;
    bool foundC = false;
    bool foundC2 = false;

    cmnClassRegister::const_iterator iter = cmnClassRegister::begin();
    const cmnClassRegister::const_iterator end = cmnClassRegister::end();
    for (; iter != end; ++iter) {
        if ((*iter).second->GetName() == "TestA") foundA = true;
        if ((*iter).second->GetName() == "TestB") foundB = true;
        if ((*iter).second->GetName() == "TestC") foundC = true;
        if ((*iter).second->GetName() == "TestC2") foundC2 = true;
    }
    CPPUNIT_ASSERT(foundA);
    CPPUNIT_ASSERT(foundB);
    CPPUNIT_ASSERT(foundC);
    CPPUNIT_ASSERT(foundC2);
}

