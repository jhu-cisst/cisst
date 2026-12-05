// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-02-04
//
// Copyright (c) 2009 Johns Hopkins University

#include <cisstVector/vctTransformationTypes.h>
#include <cisst3DUserInterface/ui3VTKForwardDeclarations.h>
#include <cisst3DUserInterface.h>
// Always include last!
#include <cisst3DUserInterface/ui3Export.h>

class Widget;

/*!  Simple cursor using a sphere for rendering.  Color, diameter and
  transparency are used to show the different states.
 */
class CISST_EXPORT cs3DObjectViewer:  public ui3VisibleObject
{
    CMN_DECLARE_SERVICES(CMN_NO_DYNAMIC_CREATION, CMN_LOG_LOD_RUN_ERROR);

    protected:

    public:
    /*!
        Constructor: called when instantiating behaviors
     */
        cs3DObjectViewer(void);

    /*!
        Destructor
     */
        ~cs3DObjectViewer();

        ui3VisibleObject * GetVisibleObject(void);

        void CreateControlPoints(void);
        std::list<vctFrm3> GetRelativeControlPoints(void);
        std::list<vctFrm3> GetSceneControlPoints(void);
        int FindClosestControlPoint(vctFrm3 CursorPos);
        
        typedef std::list<vctFrm3> ListFrameType;
        ListFrameType Frames;

    protected:
        ui3VisibleList * VisibleList;
        Widget * WidgetObject;
        std::list<vctFrm3> Rel_ControlPoints;

};


CMN_DECLARE_SERVICES_INSTANTIATION(cs3DObjectViewer);


