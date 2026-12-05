// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Caitlin Schneider
// Created on: 2008
//
// Copyright (c) 2008-2012 Johns Hopkins University

#ifndef _ui3VTKStippleActor_h
#define _ui3VTKStippleActor_h

#include <vtkOpenGLActor.h>

class vtkOpenGLRenderer;

// Always include last!
#include <cisst3DUserInterface/ui3Export.h>

class CISST_EXPORT ui3VTKStippleActor : public vtkOpenGLActor
{
 public:
    static ui3VTKStippleActor * New(void);
    virtual void PrintSelf(ostream & os, vtkIndent indent);

    // Description:
    // Actual actor render method.
    void Render(vtkRenderer * renderer, vtkMapper * mapper);
    void SetStipplePercentage(int percentage);

 protected:
    ui3VTKStippleActor();
    ~ui3VTKStippleActor();

    int StipplePercentage;

    bool Debug;
};

#endif // _ui3VT


