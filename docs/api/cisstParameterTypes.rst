cisstParameterTypes API
=======================

``cisstParameterTypes`` (``prm``) provides standardized data types for
robot state (joint positions, Cartesian poses, velocities, forces, operating
states, etc.) built on **Eigen3** types to enable "plug and play" component
interoperability across cisst/SAW components.

.. note::
   Many parameter types (e.g. ``prmPositionJointGet``, ``prmPositionCartesianGet``,
   ``prmStateJoint``, ``prmStateCartesian``) are generated at build time from
   ``.cdg`` files by ``cisstDataGenerator`` and do not appear as standalone
   source headers in the Doxygen XML. See the
   `cisstParameterTypes directory <https://github.com/jhu-cisst/cisst/tree/cisst2/cisstParameterTypes>`_
   for the full list.

Key classes
-----------

.. doxygenclass:: prmMotionBase
   :project: cisst
   :members:

.. doxygenclass:: prmForceCartesianGet
   :project: cisst
   :members:

.. doxygenclass:: prmForceCartesianSet
   :project: cisst
   :members:

.. doxygenclass:: prmVelocityJointGet
   :project: cisst
   :members:

.. doxygenclass:: prmVelocityJointSet
   :project: cisst
   :members:

.. doxygenclass:: prmVelocityCartesianSet
   :project: cisst
   :members:

.. doxygenclass:: prmEventButton
   :project: cisst
   :members:

.. doxygenclass:: prmRobotState
   :project: cisst
   :members:
