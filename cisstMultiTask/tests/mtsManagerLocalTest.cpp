// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung, Anton Deguet
// Created on: 2009-11-17
//
// Copyright (c) 2009-2026 Johns Hopkins University

#include "mtsManagerLocalTest.h"

#include <algorithm>

#include <cisstMultiTask/mtsForwardDeclarations.h>
#include <cisstMultiTask/mtsManagerLocal.h>
#include <cisstMultiTask/mtsStateTable.h>

#include "mtsTestComponents.h"

#define P1 "P1"
#define P2 "P2"
#define P1_OBJ localManager1
#define P2_OBJ localManager2

#define DEFAULT_PROCESS_NAME "LCM"

using namespace std;

mtsManagerLocalTest::mtsManagerLocalTest()
{
}

void mtsManagerLocalTest::setUp(void)
{
}

void mtsManagerLocalTest::tearDown(void)
{
}

void mtsManagerLocalTest::TestInitialize(void)
{
}

void mtsManagerLocalTest::TestConstructor(void)
{
    mtsManagerLocal * localManager = mtsManagerLocal::GetInstance();

    mtsManagerLocal::DeleteInstance();
}

void mtsManagerLocalTest::TestGetInstance(void)
{
    mtsManagerLocal * localManager = mtsManagerLocal::GetInstance();

    CPPUNIT_ASSERT(localManager);

    mtsManagerLocal::DeleteInstance();
}

void mtsManagerLocalTest::TestAddComponent(void)
{
    mtsManagerLocal * localManager = mtsManagerLocal::GetInstance();

    // Test with mtsComponent type components
    mtsTestDevice2<int> * device2 = new mtsTestDevice2<int>;

    // Invalid argument test
    CPPUNIT_ASSERT(!localManager->AddComponent(NULL));

    // Should succeed if a component is new
    CPPUNIT_ASSERT(localManager->AddComponent(device2));
    CPPUNIT_ASSERT(localManager->FindComponent(device2->GetName()));

    // Test with mtsTask type components
    mtsTestContinuous1<int> * continuous1 = new mtsTestContinuous1<int>;

    // Invalid argument test
    CPPUNIT_ASSERT(!localManager->AddComponent(NULL));

    // Should succeed if a component is new
    CPPUNIT_ASSERT(localManager->AddComponent(continuous1));
    CPPUNIT_ASSERT(localManager->FindComponent(continuous1->GetName()));

    mtsManagerLocal::DeleteInstance();
}

void mtsManagerLocalTest::TestFindComponent(void)
{
    mtsManagerLocal *localManager = mtsManagerLocal::GetInstance();

    mtsTestDevice1<int> * device1 = new mtsTestDevice1<int>;
    const std::string componentName = device1->GetName();

    CPPUNIT_ASSERT(!localManager->FindComponent(componentName));
    CPPUNIT_ASSERT(localManager->AddComponent(device1));
    CPPUNIT_ASSERT(localManager->FindComponent(componentName));

    CPPUNIT_ASSERT(localManager->RemoveComponent(componentName));
    CPPUNIT_ASSERT(!localManager->FindComponent(componentName));

    mtsManagerLocal::DeleteInstance();
}

void mtsManagerLocalTest::TestRemoveComponent(void)
{
    mtsManagerLocal *localManager = mtsManagerLocal::GetInstance();

    mtsTestDevice1<int> * device1 = new mtsTestDevice1<int>;
    const std::string componentName1 = device1->GetName();

    // Invalid argument test
    CPPUNIT_ASSERT(!localManager->RemoveComponent(NULL));
    CPPUNIT_ASSERT(!localManager->RemoveComponent("dummy"));

    CPPUNIT_ASSERT(localManager->AddComponent(device1));
    CPPUNIT_ASSERT(localManager->FindComponent(componentName1));
    CPPUNIT_ASSERT(localManager->RemoveComponent(componentName1));
    CPPUNIT_ASSERT(!localManager->FindComponent(componentName1));

    device1 = new mtsTestDevice1<int>;
    CPPUNIT_ASSERT(localManager->AddComponent(device1));
    CPPUNIT_ASSERT(localManager->FindComponent(componentName1));
    CPPUNIT_ASSERT(localManager->RemoveComponent(device1));
    CPPUNIT_ASSERT(!localManager->FindComponent(componentName1));

    mtsTestPeriodic1<int> * periodic1 = new mtsTestPeriodic1<int>;
    const std::string componentName2 = periodic1->GetName();

    CPPUNIT_ASSERT(localManager->AddComponent(periodic1));
    CPPUNIT_ASSERT(localManager->FindComponent(componentName2));
    CPPUNIT_ASSERT(localManager->RemoveComponent(componentName2));
    CPPUNIT_ASSERT(!localManager->FindComponent(componentName2));

    periodic1 = new mtsTestPeriodic1<int>;
    CPPUNIT_ASSERT(localManager->AddComponent(periodic1));
    CPPUNIT_ASSERT(localManager->FindComponent(componentName2));
    CPPUNIT_ASSERT(localManager->RemoveComponent(periodic1));
    CPPUNIT_ASSERT(!localManager->FindComponent(componentName2));

    mtsManagerLocal::DeleteInstance();
}

void mtsManagerLocalTest::TestGetComponent(void)
{
    mtsManagerLocal * localManager = mtsManagerLocal::GetInstance();

    mtsTestDevice1<int> * device1 = new mtsTestDevice1<int>;
    mtsTestDevice2<int> * device2 = new mtsTestDevice2<int>;
    mtsTestDevice3<int> * device3 = new mtsTestDevice3<int>;
    mtsComponent * nullComponent = 0;

    CPPUNIT_ASSERT_EQUAL(nullComponent, localManager->GetComponent(device1->GetName()));
    CPPUNIT_ASSERT_EQUAL(nullComponent, localManager->GetComponent(device2->GetName()));
    CPPUNIT_ASSERT_EQUAL(nullComponent, localManager->GetComponent(device3->GetName()));

    CPPUNIT_ASSERT(localManager->AddComponent(device1));
    CPPUNIT_ASSERT(localManager->AddComponent(device2));
    CPPUNIT_ASSERT(localManager->AddComponent(device3));

    CPPUNIT_ASSERT(device1 == localManager->GetComponent(device1->GetName()));
    CPPUNIT_ASSERT(device2 == localManager->GetComponent(device2->GetName()));
    CPPUNIT_ASSERT(device3 == localManager->GetComponent(device3->GetName()));

    mtsManagerLocal::DeleteInstance();
}


void mtsManagerLocalTest::TestGetNamesOfComponents(void)
{
    mtsManagerLocal * localManager = mtsManagerLocal::GetInstance();

    mtsTestDevice1<int> * device1 = new mtsTestDevice1<int>;
    mtsTestDevice2<int> * device2 = new mtsTestDevice2<int>;
    mtsTestDevice3<int> * device3 = new mtsTestDevice3<int>;

    CPPUNIT_ASSERT(localManager->AddComponent(device1));
    CPPUNIT_ASSERT(localManager->AddComponent(device2));
    CPPUNIT_ASSERT(localManager->AddComponent(device3));

    // return value
    std::vector<std::string> namesOfComponents1 = localManager->GetNamesOfComponents();
    bool found1 = false;
    bool found2 = false;
    bool found3 = false;
    CPPUNIT_ASSERT(namesOfComponents1.size() >= static_cast<size_t>(3));
    for (size_t i = 0; i < namesOfComponents1.size(); ++i) {
        if (namesOfComponents1[i] == device1->GetName()) {
            found1 = true;
        }
        else if (namesOfComponents1[i] == device2->GetName()) {
            found2 = true;
        }
        else if (namesOfComponents1[i] == device3->GetName()) {
            found3 = true;
        }
    }
    CPPUNIT_ASSERT(found1);
    CPPUNIT_ASSERT(found2);
    CPPUNIT_ASSERT(found3);

    // using placeholder
    std::vector<std::string> namesOfComponents2;
    localManager->GetNamesOfComponents(namesOfComponents2);
    found1 = false;
    found2 = false;
    found3 = false;
    CPPUNIT_ASSERT(namesOfComponents2.size() >= static_cast<size_t>(3));
    for (size_t i = 0; i < namesOfComponents2.size(); ++i) {
        if (namesOfComponents2[i] == device1->GetName()) {
            found1 = true;
        }
        else if (namesOfComponents2[i] == device2->GetName()) {
            found2 = true;
        }
        else if (namesOfComponents2[i] == device3->GetName()) {
            found3 = true;
        }
    }
    CPPUNIT_ASSERT(found1);
    CPPUNIT_ASSERT(found2);
    CPPUNIT_ASSERT(found3);

    mtsManagerLocal::DeleteInstance();
}


void mtsManagerLocalTest::TestConnectDisconnect(void)
{
    // Local connection test
    mtsManagerLocal * localManager = mtsManagerLocal::GetInstance();

    mtsTestPeriodic1<int> * periodic1 = new mtsTestPeriodic1<int>;
    mtsTestContinuous1<int> * continuous1 = new mtsTestContinuous1<int>;
    mtsTestFromCallback1<int> * fromCallback1 = new mtsTestFromCallback1<int>;
    mtsTestDevice2<int> * device2 = new mtsTestDevice2<int>;

    CPPUNIT_ASSERT(localManager->AddComponent(periodic1));
    CPPUNIT_ASSERT(localManager->AddComponent(continuous1));
    CPPUNIT_ASSERT(localManager->AddComponent(fromCallback1));
    CPPUNIT_ASSERT(localManager->AddComponent(device2));

    // Establish connections between the three components of mtsTask type
    CPPUNIT_ASSERT(localManager->Connect(periodic1->GetName(), "r1", continuous1->GetName(), "p1"));
    CPPUNIT_ASSERT(localManager->Connect(periodic1->GetName(), "r2", continuous1->GetName(), "p2"));
    CPPUNIT_ASSERT(localManager->Connect(device2->GetName(), "r1", continuous1->GetName(), "p2"));
    CPPUNIT_ASSERT(localManager->Connect(fromCallback1->GetName(), "r1", continuous1->GetName(), "p2"));

    // Should fail: already established connections
    CPPUNIT_ASSERT(!localManager->Connect(periodic1->GetName(), "r1", continuous1->GetName(), "p1"));
    CPPUNIT_ASSERT(!localManager->Connect(periodic1->GetName(), "r2", continuous1->GetName(), "p2"));
    CPPUNIT_ASSERT(!localManager->Connect(device2->GetName(), "r1", continuous1->GetName(), "p2"));
    CPPUNIT_ASSERT(!localManager->Connect(fromCallback1->GetName(), "r1", continuous1->GetName(), "p2"));

    // Both clients use "r1" on the same server. Disconnect the later one first.
    const mtsDescriptionConnection first(device2->GetName(), "r1", continuous1->GetName(), "p2");
    const mtsDescriptionConnection second(fromCallback1->GetName(), "r1", continuous1->GetName(), "p2");
    auto connections = localManager->GetListOfConnections();
    CPPUNIT_ASSERT(std::is_sorted(connections.begin(), connections.end()));
    CPPUNIT_ASSERT_EQUAL(1, int(std::count(connections.begin(), connections.end(), first)));
    CPPUNIT_ASSERT_EQUAL(1, int(std::count(connections.begin(), connections.end(), second)));

    // Another client's "r1" is connected to "p1".
    CPPUNIT_ASSERT(!localManager->Disconnect(fromCallback1->GetName(), "r1", continuous1->GetName(), "p1"));
    CPPUNIT_ASSERT(localManager->Disconnect(fromCallback1->GetName(), "r1", continuous1->GetName(), "p2"));
    connections = localManager->GetListOfConnections();
    CPPUNIT_ASSERT_EQUAL(1, int(std::count(connections.begin(), connections.end(), first)));
    CPPUNIT_ASSERT_EQUAL(0, int(std::count(connections.begin(), connections.end(), second)));

    CPPUNIT_ASSERT(localManager->Disconnect(periodic1->GetName(), "r1", continuous1->GetName(), "p1"));
    CPPUNIT_ASSERT(localManager->Disconnect(periodic1->GetName(), "r2", continuous1->GetName(), "p2"));
    CPPUNIT_ASSERT(localManager->Disconnect(device2->GetName(), "r1", continuous1->GetName(), "p2"));

    // Should succeed: new connections
    CPPUNIT_ASSERT(localManager->Connect(periodic1->GetName(), "r1", continuous1->GetName(), "p1"));
    CPPUNIT_ASSERT(localManager->Connect(periodic1->GetName(), "r2", continuous1->GetName(), "p2"));
    CPPUNIT_ASSERT(localManager->Connect(device2->GetName(), "r1", continuous1->GetName(), "p2"));
    CPPUNIT_ASSERT(localManager->Connect(fromCallback1->GetName(), "r1", continuous1->GetName(), "p2"));

    mtsManagerLocal::DeleteInstance();
}

void mtsManagerLocalTest::TestConnectLocally(void)
{
    mtsManagerLocal * localManager = mtsManagerLocal::GetInstance();

    mtsTestDevice1<int> * client = new mtsTestDevice1<int>;
    mtsTestDevice2<int> * server = new mtsTestDevice2<int>;

#define FAIL    false
#define SUCCESS true
    // test with invalid arguments
    CPPUNIT_ASSERT_EQUAL(FAIL, localManager->Connect("", "", "", ""));

    CPPUNIT_ASSERT(localManager->AddComponent(client));
    CPPUNIT_ASSERT_EQUAL(FAIL, localManager->Connect(client->GetName(), "", "", ""));

    CPPUNIT_ASSERT(localManager->AddComponent(server));
    CPPUNIT_ASSERT_EQUAL(FAIL, localManager->Connect(client->GetName(), "", server->GetName(), ""));

    CPPUNIT_ASSERT_EQUAL(FAIL, localManager->Connect(client->GetName(), "", server->GetName(), "p1"));

    CPPUNIT_ASSERT(client->GetInterfaceRequired("r1")->GetConnectedInterface() == 0);
    CPPUNIT_ASSERT_EQUAL(SUCCESS, localManager->Connect(client->GetName(), "r1", server->GetName(), "p1"));

    // Following CPPUNIT_ASSERT is not correct, since the provided interface name is specialized based on
    // the connected required interface; for example, it is called "p1[r1]" rather than just "p1".
    // CPPUNIT_ASSERT(client->GetInterfaceRequired("r1")->GetConnectedInterface() == server->GetInterfaceProvided("p1"));
    // Following is the correct implementation.
    const mtsInterfaceProvided *clientPtr = client->GetInterfaceRequired("r1")->GetConnectedInterface();
    CPPUNIT_ASSERT(clientPtr);
    const mtsInterfaceProvided *serverPtr = server->GetInterfaceProvided("p1");
    CPPUNIT_ASSERT(serverPtr);
    CPPUNIT_ASSERT_EQUAL(clientPtr->GetName(), mtsInterfaceProvided::GenerateEndUserInterfaceName(serverPtr, "r1"));

    mtsManagerLocal::DeleteInstance();
}

void mtsManagerLocalTest::TestGetIPAddressList(void)
{
    vector<string> ipList1, ipList2;
    ipList1 = mtsManagerLocal::GetIPAddressList();
    mtsManagerLocal::GetIPAddressList(ipList2);

    CPPUNIT_ASSERT_EQUAL(ipList1.size(), ipList2.size());
    for (size_t i = 0; i < ipList1.size(); ++i) {
        CPPUNIT_ASSERT_EQUAL(ipList1[i], ipList2[i]);
    }
}

CPPUNIT_TEST_SUITE_REGISTRATION(mtsManagerLocalTest);
