cisstRobot
==========

In ``cisst2``, ``cisstRobot`` has been streamlined into a compact set of robotics utilities designed to work alongside **Eigen3** and **Orocos KDL** (replacing the legacy ``robManipulator`` and ``robFunction`` classes from cisst 1.x; see :doc:`Migrating to cisst2 </getting-started/migration-cisst2>`).

All kinematics and dynamics solvers (forward/inverse kinematics, inverse dynamics, Jacobians) are provided directly by Orocos KDL (``orocos_kdl``), while ``cisstRobot`` supplies link-description loaders, Eigen/KDL conversion helpers, QR-based Jacobian mapping, and Reflexxes Type II trajectory generation.

Link Kinematics and Dynamics
----------------------------

-  ``robLinkKinematics`` (`robLinkKinematics.h <https://github.com/jhu-cisst/cisst/blob/cisst2/cisstRobot/robLinkKinematics.h>`__): abstract base class describing a single link's joint type (``cmnJointType``), active/passive flag, joint offset, joint axis (``JointAxis``), joint origin (``JointOrigin``), and zero-position link frame (``LinkFrame`` as ``Eigen::Isometry3d``).
-  ``robStandardDH`` (`robStandardDH.h <https://github.com/jhu-cisst/cisst/blob/cisst2/cisstRobot/robStandardDH.h>`__): standard Denavit-Hartenberg link parameters (``alpha``, ``a``, ``theta``, ``d``), with optional JSON loading via ``robStandardDH::Read(const Json::Value &)``.
-  ``robModifiedDH`` (`robModifiedDH.h <https://github.com/jhu-cisst/cisst/blob/cisst2/cisstRobot/robModifiedDH.h>`__): modified Denavit-Hartenberg (Craig's convention) link parameters, with optional JSON loading via ``robModifiedDH::Read(const Json::Value &)``.
-  ``robLinkDynamics`` (`robLinkDynamics.h <https://github.com/jhu-cisst/cisst/blob/cisst2/cisstRobot/robLinkDynamics.h>`__): rigid-link mass, center of mass (``Eigen::Vector3d``), and inertia tensor at the center of mass (``Eigen::Matrix3d``), with optional JSON loading via ``robLinkDynamics::Read(const Json::Value &)``.

Orocos KDL Utilities
--------------------

``cisstRobot/kdl_utilities.h`` provides conversion helpers between Eigen and Orocos KDL types as well as chain construction:

-  ``toKDL`` / ``fromKDL`` overloads for ``Eigen::Vector3d`` <-> ``KDL::Vector``, ``Eigen::VectorXd`` <-> ``KDL::JntArray``, ``Eigen::Matrix3d`` <-> ``KDL::Rotation``, ``Eigen::Isometry3d`` -> ``KDL::Frame``, and ``robLinkDynamics`` -> ``KDL::RigidBodyInertia`` (including non-allocating in-place overloads and ``Eigen::Ref`` views).
-  ``loadChain``: constructs a ``KDL::Chain`` from a ``std::vector<std::pair<std::unique_ptr<robLinkKinematics>, robLinkDynamics>>``.

Jacobian Utilities
------------------

``robJacobian`` (`robJacobian.h <https://github.com/jhu-cisst/cisst/blob/cisst2/cisstRobot/robJacobian.h>`__) wraps a ``6 x N`` Eigen Jacobian matrix together with an ``Eigen::ColPivHouseholderQR`` decomposition:

-  ``update(jacobian)`` updates the matrix and recomputes the QR decomposition.
-  ``cartesianVelocity`` / ``jointVelocity`` map between joint velocities (``Eigen::VectorXd``) and Cartesian twists (``Eigen::Vector<double, 6>``), with both returning and in-place overloads.
-  ``jointForce`` / ``cartesianForce`` map between Cartesian wrenches and joint forces/torques, with both returning and in-place overloads.

Trajectory Generation (Reflexxes)
---------------------------------

``robReflexxes`` (`robReflexxes.h <https://github.com/jhu-cisst/cisst/blob/cisst2/cisstRobot/robReflexxes.h>`__) provides an online trajectory generator based on the Reflexxes Type II library using ``Eigen::VectorXd`` inputs and outputs:

-  Configure limits and cycle time via constructors or ``Set(MaxVelocity, MaxAcceleration, [MaxJerk,] CycleTime, synchronization)`` with ``robReflexxes::SynchronizationType`` (``NONE``, ``TIME``, ``PHASE``).
-  Step the trajectory with ``Evaluate(CurrentPosition, CurrentVelocity, TargetPosition, TargetVelocity)`` and inspect ``ResultValue()`` (``robReflexxes::ResultType``) and ``Duration()``.
