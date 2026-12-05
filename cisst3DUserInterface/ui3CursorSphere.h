// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-02-04
//
// Copyright (c) 2009 Johns Hopkins University

#ifndef _ui3CursorSphere_h
#define _ui3CursorSphere_h


#include <cisstVector/vctTransformationTypes.h>
#include <cisst3DUserInterface/ui3VTKForwardDeclarations.h>
#include <cisst3DUserInterface/ui3CursorBase.h>

// Always include last!
#include <cisst3DUserInterface/ui3Export.h>

class ui3CursorSphereTip;
class ui3CursorSphereAnchor;

/*!  Simple cursor using a sphere for rendering.  Color, diameter and
  transparency are used to show the different states.
*/
class CISST_EXPORT ui3CursorSphere: public ui3CursorBase
{
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_ALLOW_DEFAULT);

protected:  
    /*! VTK objects used for the cursor itself, i.e. a simple
      sphere */
    vtkSphereSource * SphereSource;
    vtkPolyDataMapper * SphereMapper;
    vtkActor * SphereActor;

    /*! VTK objects used for the "anchor" */
    vtkLineSource * LineSource;
    vtkPolyDataMapper * LineMapper;
    vtkActor * LineActor;

public:
    /*!
     Constructor: called when instantiating behaviors
    */
    ui3CursorSphere(void);

    /*!
     Destructor
    */
    ~ui3CursorSphere();

    void SetPressed(bool pressed);

    void Set2D(bool is2D);

    void SetClutched(bool clutched);

    ui3VisibleObject * GetVisibleObject(void);

    void SetTransformation(vctDoubleFrm3 & frame);

protected:
    void UpdateColor(void);

    bool IsPressed;
    bool Is2D;
    bool IsClutched;
    
    ui3CursorSphereTip * VisibleTip;
    ui3CursorSphereAnchor * VisibleAnchor;
    ui3VisibleList * VisibleList;
};


CMN_DECLARE_SERVICES_INSTANTIATION(ui3CursorSphere);


#endif // _ui3CursorSphere_h
