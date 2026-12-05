// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Ofri Sadowsky
// Created on: 2003
//
// Copyright (c) 2003-2007 Johns Hopkins University

#ifndef _nmrDynAllocPolynomialContainer_h
#define _nmrDynAllocPolynomialContainer_h

#include <cisstNumerical/nmrPolynomialContainer.h>
#include <cisstNumerical/nmrExport.h>

class CISST_EXPORT nmrDynAllocPolynomialContainer : public nmrPolynomialContainer<void *>
{
public:
	typedef nmrPolynomialContainer<void *> BaseType;

	nmrDynAllocPolynomialContainer(unsigned int numVariables, unsigned int minDegree, unsigned int maxDegree)
		: BaseType(numVariables, minDegree, maxDegree)
	{}

    virtual void SerializeTermInfo(std::ostream & output, const TermConstIteratorType & termIterator) const = 0;
    virtual void DeserializeTermInfo(std::istream & input, TermIteratorType & termIterator) = 0;

private:
	nmrDynAllocPolynomialContainer(const nmrDynAllocPolynomialContainer & other);
	nmrDynAllocPolynomialContainer & operator=(const nmrDynAllocPolynomialContainer & other);
};


#endif
