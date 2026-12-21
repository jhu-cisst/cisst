// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-29
//
// Copyright (c) 2009-2012 Johns Hopkins University

#include "prmPositionCartesianGetTest.h"
#include "prmTestGenericObjectConstructor.h"

#include <cisstParameterTypes/prmPositionCartesianGet.h>
#include <Eigen/Geometry>

void prmPositionCartesianGetTest::TestConstructors(void)
{
    // make sure the constructors call the mtsGenericObject constructor
    prmPositionCartesianGet position;
    prmTestGenericObjectConstructor(position);

    // modify some values and then use copy constructor
    prmTestGenericObjectConstructorSwapValues(position);
    position.Position().translation() = Eigen::Vector3d::Random() * 10.0;;
    position.Position().linear() = Eigen::Quaterniond::UnitRandom().toRotationMatrix();
    prmPositionCartesianGet positionCopy(position);
    prmTestGenericObjectCopyConstructor(position, positionCopy);
    CPPUNIT_ASSERT(position.Position().matrix() == positionCopy.Position().matrix());
}


void prmPositionCartesianGetTest::TestBinarySerializationStream(void)
{
    cmnDataFormat local, remote;
    std::stringstream stream;
    prmPositionCartesianGet p1, p2, pReference;
    pReference.Position().translation() = Eigen::Vector3d::Random() * 10.0;;
    pReference.Position().linear() = Eigen::Quaterniond::UnitRandom().toRotationMatrix();
    pReference.Timestamp() = 3.14;
    p1 = pReference;
    cmnData<prmPositionCartesianGet>::SerializeBinary(p1, stream);
    p1.Position() = p1.Position().Identity();
    cmnData<prmPositionCartesianGet>::DeSerializeBinary(p2, stream, local, remote);
    CPPUNIT_ASSERT(pReference.Position().matrix() == p2.Position().matrix());
    CPPUNIT_ASSERT_EQUAL(pReference.Timestamp(), p2.Timestamp());
}


void prmPositionCartesianGetTest::TestTextSerializationStream(void)
{
    cmnDataFormat local, remote;
    std::stringstream stream;
    prmPositionCartesianGet p1, p2, pReference;
    pReference.Position().translation() = Eigen::Vector3d::Random() * 10.0;;
    pReference.Position().linear() = Eigen::Quaterniond::UnitRandom().toRotationMatrix();
    pReference.Timestamp() = 3.14;
    p1 = pReference;
    cmnData<prmPositionCartesianGet>::SerializeText(p1, stream, ',');
    p1.Position() = p1.Position().Identity();
    cmnData<prmPositionCartesianGet>::DeSerializeText(p2, stream, ',');
    CPPUNIT_ASSERT(pReference.Position().matrix().isApprox(p2.Position().matrix(), 0.01)); // precision lost in conversion to/from strings
    CPPUNIT_ASSERT_DOUBLES_EQUAL(pReference.Timestamp(), p2.Timestamp(), 0.01);
}
