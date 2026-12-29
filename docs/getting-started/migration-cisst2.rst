.. _migration-cisst2:

Migrating from cisst 1.x (``devel``) to ``cisst2``
==================================================

The ``cisst2`` branch modernizes the cisst codebase around C++17, Eigen3, Orocos KDL, and ``pybind11``, while removing legacy libraries and obsolete platform/API layers. This page summarizes the breaking changes and their replacements when migrating from ``devel``.

Build System & Dependencies
---------------------------

-  **C++17 required**: all cisst libraries now require C++17 (``cxx_std_17``) and CMake 3.16+.
-  **Eigen3 (required)**: replaces ``cisstVector`` and ``cisstNumerical``. An installed Eigen 3.4 or newer (5.x supported) is required.
-  **Orocos KDL (required)**: ``orocos_kdl`` is now a required dependency for kinematics and dynamics alongside ``cisstRobot``.
-  **EigenQt replaces ``cisstVectorQt``**. Qt builds require `jhu-cisst/eigen-qt <https://github.com/jhu-cisst/eigen-qt>`__ built with the same Qt major version as cisst.
-  **Qt dependency downloads** now use separate options in place of ``CISST_USE_EXTERNAL``. In Qt builds, ``CISST_FETCH_EIGENQT`` defaults to ``ON`` and ``CISST_FETCH_QTNODES`` defaults to ``ON`` only when ``pkg-config`` detects Graphviz. Set either option to ``OFF`` to require an installed package for that dependency.
-  **JsonCpp** and **spdlog** (required): ``spdlog`` (``spdlog::spdlog``) replaces ``cmnLogger``, the ``CMN_LOG_*`` macros, ``cmnLogLoD``, the multiplexer streambufs, and ``cmnPrintf``.
-  **CppUnit** must be installed before configuring with ``CISST_BUILD_TESTS=ON``.
-  **pybind11 replaces SWIG**:

   -  CMake option ``CISST_HAS_SWIG_PYTHON`` is replaced by ``CISST_HAS_PYTHON``.
   -  CMake macro ``cisst_add_swig_module`` is replaced by ``cisst_add_pybind11_module``.
   -  ``cisstDataGenerator`` now generates pybind11 bindings via ``--python-file`` (exposed by ``cisst_data_generator`` as ``${PREFIX}_CISST_DG_PYTHON_SRCS``).

-  **SI units are always used**: the ``CISST_USE_SI_UNITS`` CMake option has been removed; internal units are always meters, kilograms, seconds, and radians.
-  **Platform cleanup**: support for RTAI, Solaris, and Cygwin has been removed. On Windows, ``vcpkg.json`` includes ``eigen3`` and ``orocos-kdl``, and a PowerShell environment script (``cisstvars.ps1``) is generated alongside ``cisstvars.bat``.

Removed Libraries
-----------------

The following libraries have been removed from cisst:

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Removed Library
     - Replacement / Notes
   * - ``cisstVector``
     - Use **Eigen3** (``Eigen::Vector*``, ``Eigen::Matrix*``, ``Eigen::Isometry3d``, ``Eigen::Quaterniond``, etc.) together with ``cmnDataFunctionsEigen.h`` for cisst serialization and ``mtsGenericObjectProxy`` for ``cisstMultiTask``.
   * - ``cisstVectorQt``
     - Use **EigenQt** (`jhu-cisst/eigen-qt <https://github.com/jhu-cisst/eigen-qt>`__).
   * - ``cisstNumerical`` (and ``cisstNetlib``)
     - Use **Eigen3** decompositions and solvers.
   * - ``cisstStereoVision``
     - Removed.
   * - ``cisstMesh``
     - Removed.
   * - ``cisst3DUserInterface``
     - Removed.

Library API Changes
-------------------

cisstCommon
~~~~~~~~~~~

-  **Registered objects and data objects are separate**: ``cmnGenericObject`` is
   renamed to ``cmnRegisteredObject``; include ``<cisstCommon/cmnRegisteredObject.h>``.
   It provides class services, factories, readable descriptions, and logging.
   Serialization and ``ReconstructFrom`` now belong to ``mtsGenericObject``.
   Plugins remain registered objects; their serialized constructor arguments are
   data objects. Classes using virtual data methods must derive from
   ``mtsGenericObject`` or use concrete methods and ``cmnData<T>`` traits.
-  **Polymorphic serializers moved**: ``cmnSerializer`` and ``cmnDeSerializer``
   become ``mtsSerializer`` and ``mtsDeSerializer`` in cisstMultiTask. Include
   ``<cisstMultiTask/mtsSerializer.h>`` / ``<cisstMultiTask/mtsDeSerializer.h>``
   and link cisstMultiTask. Their object interfaces use ``mtsGenericObject``;
   the serialized representation and concrete registered class names are unchanged.
   Rebuild dependent libraries and Python extensions; no old-name aliases are provided.

-  **``cmnPath`` renamed to ``cmnSearchPath``**: modernized around ``std::filesystem::path`` (with UTF-8 ``std::string`` overloads and ``cmnSearchPath::Position::HEAD`` / ``TAIL``).
-  **Eigen and STL serialization**: added ``cmnDataFunctionsEigen.h`` and ``cmnDataFunctionsEigenJSON.h`` for Eigen matrices, vectors, arrays, ``Eigen::Quaternion``, ``Eigen::Transform``, and ``Eigen::Rotation2D``; added ``cmnDataFunctionsPath.h`` for ``std::filesystem::path``; improved ``std::vector`` (including ``std::vector<bool>``) and ``std::array`` support.
-  **Removed utilities**: removed ``cmnGenericObjectProxy``, ``cmnPlugin``, ``cmnRandomSequence``, and ``cmnIsNan`` / ``cmnIsFinite`` (use standard C++ ``std::isnan``, ``std::isfinite``, and ``<random>``).
-  **``spdlog`` replaces ``cmnLogger`` and ``CMN_LOG_*`` macros**:

   -  Include ``<cisstCommon/cmnLog.h>`` (also included by ``cmnRegisteredObject.h``).
   -  ``cmnLogger``, ``cmnLogLoD``, ``cmnLODOutputMultiplexer``, ``cmnLODMultiplexerStreambuf``, ``cmnMultiplexerStreambuf*``, ``cmnOutputMultiplexer``, and ``cmnPrintf`` have been removed.
   -  In ``cmnRegisteredObject`` / ``mtsComponent`` classes, call ``this->Logger()->error/warn/info/debug(...)`` (per-component named loggers on ``mtsComponent``). In free functions or standalone classes, call ``cmnLog::Logger()->...``.
   -  Use ``fmt::format(...)`` (available via ``<cisstCommon/cmnLog.h>``) instead of ``cmnPrintf``.
   -  Use ``cmnLogStreambuf`` when an ``std::ostream`` must forward line-by-line into a ``spdlog::logger``.
   -  ``CMN_DECLARE_SERVICES`` / ``CMN_DECLARE_SERVICES_EXPORT`` now take a single argument (the ``lod`` parameter and per-class ``LogMask`` / ``InitialLoD`` have been removed).
   -  In Python, ``cisstCommon.cmnLogger`` and ``CMN_LOG_*`` constants are replaced by ``cisstCommon.cmnLog`` and ``cisstCommon.cmnLogLevel`` (``trace``, ``debug``, ``info``, ``warn``, ``err``, ``critical``, ``off``).

cisstOSAbstraction
~~~~~~~~~~~~~~~~~~

Several OS wrappers were replaced by standard C++17 primitives:

-  **``osaThread`` / ``osaThreadAdapter``** removed -> use ``std::thread``.
-  **``osaMutex`` / ``osaCriticalSection``** removed -> use ``std::mutex`` / ``std::lock_guard`` / ``std::unique_lock``.
-  **``osaThreadSignal``** rewritten using ``std::condition_variable``.
-  **``osaGetTime.h`` renamed to ``osaTime.h``** and modernized with ``std::chrono`` (added ``getTimestamp``, ``durationToSeconds``, ``durationFromSeconds``); **``osaTimeServer``** removed.
-  **``osaSleep``** simplified and overloaded for ``std::chrono::duration``; **``osaStopwatch``** modernized.
-  **Removed classes**: ``osaTripleBuffer``, ``osaDynamicLoaderAndFactory``, ``osaCPUAffinity``, ``osaForwardDeclarations``, and ``osaThreadBuddy::IsPeriodic``.

cisstMultiTask
~~~~~~~~~~~~~~

-  **Numeric connection IDs removed**. Call ``Disconnect(clientComponent, requiredInterface, serverComponent, providedInterface)`` or pass an ``mtsDescriptionConnection`` to ``mtsManagerComponentServices::Disconnect``. Connection lists are sorted by client and server endpoint names. Rebuild consumers because the layout and serialized representation of ``mtsDescriptionConnection`` changed.
-  **Input/output interfaces removed**: ``mtsInterfaceInput`` and ``mtsInterfaceOutput`` have been removed; components use only provided (``mtsInterfaceProvided``) and required (``mtsInterfaceRequired``) interfaces.
-  **Process names stripped from APIs**: obsolete process-name parameters were removed from ``mtsManagerLocal``, ``mtsManagerComponent``, ``mtsManagerComponentServices``, ``mtsParameterTypes``, and Python bindings. Commands such as ``GetNamesOfComponents``, ``GetDescriptionsOfComponents``, and ``GetListOfComponentClasses`` are now ``Read`` commands without a process-name argument.
-  **``std::chrono`` timing**: ``mtsStateTable`` ``Tic``/``Toc`` timestamps now use ``std::chrono::steady_clock`` instead of ``osaTimeServer``.
-  **Eigen support**: ``mtsGenericObjectProxy`` supports Eigen types; removed ``mtsVector``, ``mtsFixedSizeVector``, ``mtsMatrix``, ``mtsTransformationTypes``.
-  **Queue & mailbox overhaul**: unified ``mtsQueue`` and ``mtsQueueGeneric`` into ``mtsQueue``, added a Reserve/Commit/Rollback API, and fixed lost wakeups in mailboxes by committing arguments before waking the consumer.
-  **Callable refactoring**: consolidated ``mtsCallable*`` headers into ``mtsCallable.h``.
-  **Removed legacy tools, widgets, and classes**: removed ``cisstComponentGenerator`` (and ``mtsComponentGeneratorMacros.h``), ``cisstComponentManager`` interpreter, obsolete ``mtsQtWidget*`` classes (use ``mtsComponentViewerQt`` / ``mtsQtCommandSelector`` / EigenQt widgets), ``mtsStateData``, ``mtsHistory``, ``mtsTaskManager``, ``mtsMacros``, and ``mtsLODMultiplexerStreambuf``.

cisstParameterTypes
~~~~~~~~~~~~~~~~~~~

-  All parameter types (such as ``prmPositionCartesianGet``, ``prmPositionCartesianSet``, ``prmPositionJointGet``, ``prmStateJoint``, ``prmStateCartesian``, ``prmForceCartesianGet``, etc.) have been ported from ``cisstVector`` types to **Eigen** types (e.g., ``Eigen::Isometry3d``, ``Eigen::VectorXd``, ``Eigen::Vector3d``, ``Eigen::Matrix3d``).
-  Qt widgets in ``cisstParameterTypesQt`` now use **EigenQt** instead of ``cisstVectorQt``.
-  Removed deprecated types: ``prmActuatorParameters``, ``prmActuatorState``, ``prmCollaborativeControlForce``, and ``prmQtWidgetEventButtonsComponent``.

cisstRobot
~~~~~~~~~~

-  ``cisstRobot`` has been streamlined into a compact set of robotics utilities alongside **Orocos KDL** and **Eigen**:

   -  ``kdl_utilities.h``: Eigen <-> KDL conversions (``toKDL``, ``fromKDL``) and ``loadChain`` to build a ``KDL::Chain``.
   -  ``robLinkKinematics``, ``robStandardDH``, ``robModifiedDH``, ``robLinkDynamics``: link kinematics and dynamics models with JSON loading.
   -  ``robJacobian``: QR-based Jacobian twist/velocity and wrench/torque utilities.
   -  ``robReflexxes``: Reflexxes Type II trajectory generator ported to Eigen vectors.

-  Removed ``robManipulator``, ``robFunction*`` (``robLinearRn``, ``robQuintic``, ``robLSPB``, ``robSLERP``, ``robCubicSO3``, etc.), ``robDH``, ``robHayati``, ``robJoint``, ``robKinematics``, ``robLink``, ``robMass``, ``robPD``, ``robComputedTorque``, ``robControllerJoints``, and the ``BH`` / ``SAH`` hand models.

Generic objects and data traits
-------------------------------

-  Replace ``ToStream`` and ``ToString`` with ``HumanReadable()``. Stream insertion calls this method.
-  Replace ``ToStreamRaw`` with ``SerializeText(stream, delimiter)`` for values and
   ``SerializeDescription(delimiter, prefix)`` for the corresponding field names.
   Read values with ``DeSerializeText(stream, delimiter)``. The default delimiter is a comma.
-  Replace ``SerializeRaw`` and ``DeSerializeRaw`` with ``SerializeBinary`` and ``DeSerializeBinary``.
   The reader takes the local and remote ``cmnDataFormat`` after the stream.
   ``mtsSerializer`` and ``mtsDeSerializer`` use binary traits and assume matching native formats.
-  The indexed ``Scalar`` accessors and their count and description helpers have been removed.
   Access typed members directly for numerical processing.

Regenerate classes from their ``.cdg`` files and rebuild dependent code. Existing binary
recordings may be incompatible with the new format.
