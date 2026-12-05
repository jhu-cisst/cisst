# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Copyright (c) 2003-2011 Johns Hopkins University

# All cisstRobot applications
project (cisstRobotApplications)

cisst_offer_application (cisstRobot RandomJoints ON)
cisst_offer_application (cisstRobot ForwardKinematics ON)
cisst_offer_application (cisstRobot KinematicsIdentification ON)
cisst_offer_application (cisstRobot RobotSensorCalibration ON)
