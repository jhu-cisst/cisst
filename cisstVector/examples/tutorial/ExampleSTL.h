// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Ofri Sadowsky
// Created on: 2003-10-15
//
// Copyright (c) 2003-2007 Johns Hopkins University

// [doc-example-start]
void ExampleSTL(void) {
    typedef vctFixedSizeVector<double, 6> VectorType;

    VectorType vector1;
    size_t value = vector1.size();
    const VectorType::iterator end = vector1.end();
    VectorType::iterator iter;
    // fill with numbers using iterators
    for (iter = vector1.begin(); iter != end; ++iter) {
        *iter = value--;
    }
    std::cout << vector1 << std::endl;
    // sort using std::sort.  cool isn't it?
    std::sort(vector1.begin(), vector1.end());
    std::cout << vector1 << std::endl;
}
// [doc-example-end]
