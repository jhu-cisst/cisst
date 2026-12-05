// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ofri Sadowsky, Anton Deguet
// Created on: 2004-07-12
//
// Copyright (c) 2004-2007 Johns Hopkins University

#include "vctVarStrideVectorIteratorTest.h"

#include <algorithm>


void vctVarStrideVectorIteratorTest::TestIncrementDecrementForVector(void) {
    VectorType::const_iterator iterator = MyVector.begin();
	VectorType::size_type position = RandomGenerator.ExtractRandomSizeT(0, MyVector.size());
    iterator += position;
    VectorIteratorTest::TestIncrementDecrement(iterator);
}


void vctVarStrideVectorIteratorTest::TestIncrementDecrementForSubsequence1(void) {
    Subsequence1Type::const_iterator iterator = Subsequence1.begin();
	Subsequence1Type::size_type position = RandomGenerator.ExtractRandomSizeT(0, Subsequence1.size());
    iterator += position;
    Subsequence1Test::TestIncrementDecrement(iterator);
}


void vctVarStrideVectorIteratorTest::TestDecrementIncrementForVector(void) {
    VectorType::const_iterator iterator = MyVector.begin();
	VectorType::size_type position = RandomGenerator.ExtractRandomSizeT(0, MyVector.size());
    iterator += position;
    VectorIteratorTest::TestDecrementIncrement(iterator);
}


void vctVarStrideVectorIteratorTest::TestDecrementIncrementForSubsequence1(void) {
    Subsequence1Type::const_iterator iterator = Subsequence1.begin();
	Subsequence1Type::size_type position = RandomGenerator.ExtractRandomSizeT(0, Subsequence1.size());
    iterator += position;
    Subsequence1Test::TestDecrementIncrement(iterator);
}


void vctVarStrideVectorIteratorTest::TestPreAndPostIncrementAndDecrementForVector(void) {
    VectorType::const_iterator iterator = MyVector.begin();
	VectorType::size_type position = RandomGenerator.ExtractRandomSizeT(2, MyVector.size() - 2);
    iterator += position;
    VectorIteratorTest::TestPreAndPostIncrementAndDecrement(iterator);
}


void vctVarStrideVectorIteratorTest::TestPreAndPostIncrementAndDecrementForSubsequence1(void) {
    Subsequence1Type::const_iterator iterator = Subsequence1.begin();
	Subsequence1Type::size_type position = RandomGenerator.ExtractRandomSizeT(2, Subsequence1.size() - 2);
    iterator += position;
    Subsequence1Test::TestPreAndPostIncrementAndDecrement(iterator);
}


void vctVarStrideVectorIteratorTest::TestContainerSizeForIncrementVector(void) {
    VectorIteratorTest::TestContainerSizeForIncrement(MyVector);
}


void vctVarStrideVectorIteratorTest::TestContainerSizeForDecrementVector(void) {
    VectorIteratorTest::TestContainerSizeForIncrement(MyVector);
}


void vctVarStrideVectorIteratorTest::TestContainerSizeForReverseIncrementVector(void) {
    VectorIteratorTest::TestContainerSizeForReverseIncrement(MyVector);
}


void vctVarStrideVectorIteratorTest::TestContainerSizeForReverseDecrementVector(void) {
    VectorIteratorTest::TestContainerSizeForReverseIncrement(MyVector);
}


void vctVarStrideVectorIteratorTest::TestAdditionAndSubtractionSymmetryForVector(void) {
    VectorType::const_iterator iterator = MyVector.begin();
    VectorType::difference_type position = RandomGenerator.ExtractRandomSizeT(0, MyVector.size());
    iterator += position;
    VectorType::difference_type difference = RandomGenerator.ExtractRandomPtrdiffT(-position, MyVector.size() - position);
    VectorIteratorTest::TestAdditionAndSubtractionSymmetry(iterator, difference);
}


void vctVarStrideVectorIteratorTest::TestAdditionAndIncrementEquivalenceForVector(void) {
    VectorType::const_iterator iterator = MyVector.begin();
    VectorType::size_type position = RandomGenerator.ExtractRandomSizeT(0, MyVector.size());
    iterator += position;
	VectorType::difference_type difference = RandomGenerator.ExtractRandomPtrdiffT(0, std::min(position, MyVector.size() - position) );
    VectorIteratorTest::TestAdditionAndIncrementEquivalence(iterator, difference);
}


void vctVarStrideVectorIteratorTest::TestOrderingForVector(void) {
    VectorType::const_iterator iterator = MyVector.begin();
    VectorType::size_type position = RandomGenerator.ExtractRandomSizeT(0, MyVector.size());
    iterator += position;
	VectorType::difference_type difference = RandomGenerator.ExtractRandomPtrdiffT(0, std::min(position, MyVector.size() - position) );
    VectorIteratorTest::TestOrdering(iterator, difference);
}


void vctVarStrideVectorIteratorTest::TestContainerSizeForIncrementSubsequence1(void) {
    Subsequence1Test::TestContainerSizeForIncrement(Subsequence1);
}


void vctVarStrideVectorIteratorTest::TestContainerSizeForDecrementSubsequence1(void) {
    Subsequence1Test::TestContainerSizeForIncrement(Subsequence1);
}


void vctVarStrideVectorIteratorTest::TestContainerSizeForReverseIncrementSubsequence1(void) {
    Subsequence1Test::TestContainerSizeForReverseIncrement(Subsequence1);
}


void vctVarStrideVectorIteratorTest::TestContainerSizeForReverseDecrementSubsequence1(void) {
    Subsequence1Test::TestContainerSizeForReverseIncrement(Subsequence1);
}


void vctVarStrideVectorIteratorTest::TestAdditionAndSubtractionSymmetryForSubsequence1(void) {
    Subsequence1Type::const_iterator iterator = Subsequence1.begin();
    Subsequence1Type::difference_type position = RandomGenerator.ExtractRandomSizeT(0, Subsequence1.size());
    iterator += position;
    Subsequence1Type::difference_type difference = RandomGenerator.ExtractRandomPtrdiffT(-position, Subsequence1.size() - position);
    Subsequence1Test::TestAdditionAndSubtractionSymmetry(iterator, difference);
}


void vctVarStrideVectorIteratorTest::TestAdditionAndIncrementEquivalenceForSubsequence1(void) {
    Subsequence1Type::const_iterator iterator = Subsequence1.begin();
    Subsequence1Type::size_type position = RandomGenerator.ExtractRandomSizeT(0, Subsequence1.size());
    iterator += position;
	Subsequence1Type::difference_type difference = RandomGenerator.ExtractRandomPtrdiffT(0, std::min(position, Subsequence1.size() - position) );
    Subsequence1Test::TestAdditionAndIncrementEquivalence(iterator, difference);
}


void vctVarStrideVectorIteratorTest::TestOrderingForSubsequence1(void) {
    Subsequence1Type::const_iterator iterator = Subsequence1.begin();
    Subsequence1Type::size_type position = RandomGenerator.ExtractRandomSizeT(0, Subsequence1.size());
    iterator += position;
	Subsequence1Type::difference_type difference = RandomGenerator.ExtractRandomPtrdiffT(0, std::min(position, Subsequence1.size() - position) );
    Subsequence1Test::TestOrdering(iterator, difference);
}


CPPUNIT_TEST_SUITE_REGISTRATION(vctVarStrideVectorIteratorTest);

