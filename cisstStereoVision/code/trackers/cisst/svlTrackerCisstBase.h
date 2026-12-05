// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Robert Jacques & Maneesh Dewan (?)
// Created on: 2007
//
// Copyright (c) 2006-2007 Johns Hopkins University

#ifndef _svlTrackerCisstBase_h
#define _svlTrackerCisstBase_h

#include <cisstStereoVision/svlTypes.h>


class svlTrackerCisstBase
{
public:
	svlTrackerCisstBase() {}
	virtual ~svlTrackerCisstBase() {}

	// typedefs used

	// Data type for image to interface with Siemens Radbuilder and ICE programs
	typedef unsigned short InterfaceImType;
	//Basic numeric type for processing, should be a real type
	typedef double RealType;
	//A matrix data type
	typedef vctDynamicMatrix < RealType > MatrixType;
	//Datatype for indexes
	typedef MatrixType::index_type IndexType;


	virtual void setTemplateSize(IndexType rows, IndexType cols) = 0;
	virtual void setTemplateLookahead(IndexType number) = 0;
	virtual void setTemplateCenter(IndexType r, IndexType c) = 0;
	virtual void pushTemplate(InterfaceImType *src, IndexType src_rows, IndexType src_cols) = 0;
	virtual void pushSelectedTemplate(IndexType index) = 0;
	virtual void setWindowSize(IndexType rows, IndexType cols) = 0;
	virtual void setWindowCenter(IndexType r, IndexType c) = 0;
	virtual void setWindowPosition(IndexType r, IndexType c) = 0;
	virtual void setInitPosition(IndexType r, IndexType c) = 0;
	virtual void initializeTrack() =0;
	virtual void setCurrentimageSize(IndexType rows, IndexType cols) = 0;
	virtual void setImageSize(IndexType rows, IndexType cols) = 0;
	virtual IndexType getCurrentimageNumRows() = 0;
	virtual IndexType getCurrentimageNumCols() = 0;
	virtual void copyCurrentImage(InterfaceImType *src, IndexType src_rows, IndexType src_cols) = 0;
	virtual RealType getOutputPosX() = 0;
	virtual RealType getOutputPosY() = 0;
	virtual void updateTrack() = 0;
	virtual void resetTrack() = 0;
};

#endif // _svlTrackerCisstBase_h

