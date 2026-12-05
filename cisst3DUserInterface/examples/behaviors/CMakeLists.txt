# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2005-2026 Johns Hopkins University

add_library (ui3ExBehaviors
             ${IS_SHARED}
             ui3BehaviorsExport.h
             SimpleBehavior.h
             SimpleBehavior.cpp
             MeasurementBehavior.h
             MeasurementBehavior.cpp
             MapBehavior.h
             MapBehavior.cpp
             ImageViewer.h
             ImageViewer.cpp
             ImageViewerKidney.h
             ImageViewerKidney.cpp
             RegistrationBehavior.h
             RegistrationBehavior.cpp
             ManualRegistration.h
             ManualRegistration.cpp
             PNGViewer3D.h
             PNGViewer3D.cpp
             VideoViewer3D.h
             VideoViewer3D.cpp
             )
set_property (TARGET ui3ExBehaviors PROPERTY FOLDER "cisst3DUserInterface/examples")

target_link_libraries (ui3ExBehaviors
                       cisstCommon cisstVector cisstOSAbstraction cisstMultiTask
                       cisstStereoVision cisstRobot cisstParameterTypes cisst3DUserInterface)
