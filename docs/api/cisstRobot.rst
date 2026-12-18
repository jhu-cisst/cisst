cisstRobot API
==============

``cisstRobot`` (``rob``) provides lightweight robotics utilities built on
**Eigen3** and **Orocos KDL**: link kinematics/dynamics loaders, Eigen/KDL
conversions, QR-based Jacobian utilities, and Reflexxes Type II trajectory
generation.

.. note::
   See the `cisstRobot headers <https://github.com/jhu-cisst/cisst/tree/cisst2/cisstRobot>`_
   for ``kdl_utilities.h`` (``toKDL``, ``fromKDL``, ``loadChain``),
   ``robLinkKinematics``, and ``robJacobian`` in addition to the documented
   classes below.

Key classes
-----------

.. doxygenclass:: robStandardDH
   :project: cisst
   :members:

.. doxygenclass:: robModifiedDH
   :project: cisst
   :members:

.. doxygenclass:: robLinkDynamics
   :project: cisst
   :members:

.. doxygenclass:: robReflexxes
   :project: cisst
   :members:
