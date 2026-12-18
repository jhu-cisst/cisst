cisst Libraries overview
========================

+----------------------+------------------------------------------------------------------------------------------------------------------+----------+
| Library              | Description                                                                                                      | Status   |
+======================+==================================================================================================================+==========+
| cisstCommon          | Common infrastructure such as logging, class and object registries, serialization and de-serialization, etc.     | Stable   |
+----------------------+------------------------------------------------------------------------------------------------------------------+----------+
| cisstInteractive     | C++ classes and Python scripts for the Interactive Research Environment (IRE)                                    | Stable   |
+----------------------+------------------------------------------------------------------------------------------------------------------+----------+
| cisstOSAbstraction   | OS utilities (serial ports, sockets, pipes, dynamic loading, timers, thread signals/buddies) for Win/Linux/macOS | Stable   |
+----------------------+------------------------------------------------------------------------------------------------------------------+----------+
| cisstMultiTask       | Component-based framework for defining tasks and devices, provided and required interfaces, and command objects  | Stable   |
+----------------------+------------------------------------------------------------------------------------------------------------------+----------+
| cisstParameterTypes  | Standard data types (Eigen-based) used by command objects in the component-based framework                       | Stable   |
+----------------------+------------------------------------------------------------------------------------------------------------------+----------+
| cisstRobot           | Lightweight robotics utilities provided alongside Eigen3 and Orocos KDL                                          | Stable   |
+----------------------+------------------------------------------------------------------------------------------------------------------+----------+

Most libraries also come with examples and test programs.

SAW components overview
=======================

The SAW package currently contains the following **active** components:

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Component
     - Description
   * - `saw3Dconnexion <https://github.com/jhu-saw/saw3Dconnexion>`__
     - Interface to 3D Connexion Space Navigator 3D mouse
   * - `sawATIForceSensor <https://github.com/jhu-saw/sawATIForceSensor>`__
     - Interface to ATI force sensor (Ethernet)
   * - `sawAtracsysFusionTrack <https://github.com/jhu-saw/sawAtracsysFusionTrack>`__
     - Interface to Atracsys fusionTrack
   * - `sawControllers <https://github.com/jhu-saw/sawControllers>`__
     - Various control components, including PD (with gravity comp.), PID, teleoperation
   * - `sawCopleyController <https://github.com/jhu-saw/sawCopleyController>`__
     - Interface to Copley Xenus motor controller
   * - `sawDATAQSerial <https://github.com/jhu-saw/sawDATAQSerial>`__
     - DATAQ serial port
   * - `sawForceDimensionSDK <https://github.com/jhu-saw/sawForceDimensionSDK>`__
     - Interface to the ForceDimension SDK, supports haptic devices Omega, Sigma and Novint Falcons
   * - `sawGalilController <https://github.com/jhu-saw/sawGalilController>`__
     - Interface to Galil motor controller
   * - `sawGenericInput <https://github.com/jhu-saw/sawGenericInput>`__
     - Reads Linux input devices such as keyboards, pedals, and joysticks through evdev
   * - `sawHaplyService <https://github.com/jhu-saw/sawHaplyService>`__
     - Interface to Haply haptic devices
   * - `sawIntuitiveDaVinci <https://github.com/jhu-saw/sawIntuitiveDaVinci>`__
     - Interface to da Vinci surgical robot via read-only research interface (requires license and library from Intuitive Surgical)
   * - `sawIntuitiveResearchKit <https://github.com/jhu-dvrk/sawIntuitiveResearchKit>`__
     - Components for the da Vinci Research Kit
   * - `sawJoystick <https://github.com/jhu-saw/sawJoystick>`__
     - Interface to joysticks
   * - `sawKeyboard <https://github.com/jhu-saw/sawKeyboard>`__
     - Keyboard interface (generate commands or events from key presses)
   * - `sawMaxonEPOS <https://github.com/jhu-saw/sawMaxonEPOS>`__
     - Interface to Maxon controllers using the EPOS Command Library over USB
   * - `sawNDITracker <https://github.com/jhu-saw/sawNDITracker>`__
     - Interface to Northern Digital Inc. (NDI) tracking systems that use a serial port; includes Polaris and Aurora
   * - `sawOpenIGTLink <https://github.com/jhu-saw/sawOpenIGTLink>`__
     - Bridge between *cisst* interfaces and OpenIGTLink
   * - `sawOpenXR <https://github.com/jhu-saw/sawOpenXR>`__
     - OpenXR headset and controller interface for the dVRK surgeon console
   * - `sawOptoforceSensor <https://github.com/jhu-saw/sawOptoforceSensor>`__
     - Interface to OptoForce force sensors using a serial port over USB
   * - `sawPolhemusTracker <https://github.com/jhu-saw/sawPolhemusTracker>`__
     - Interface to the Polhemus Viper electromagnetic tracker on Linux
   * - `sawPSMove <https://github.com/jhu-saw/sawPSMove>`__
     - Interface to PlayStation Move controllers on Linux using PSMoveAPI
   * - `sawRobotIO1394 <https://github.com/jhu-saw/sawRobotIO1394>`__
     - Interface to custom `IEEE-1394 (Firewire) motor controller <https://github.com/jhu-cisst/mechatronics>`__
   * - `sawSartoriusScale <https://github.com/jhu-saw/sawSartoriusScale>`__
     - Interface to high-precision scale
   * - `sawSensablePhantom <https://github.com/jhu-saw/sawSensablePhantom>`__
     - Interface to Sensable Phantom haptic device (e.g., Phantom Omni)
   * - `sawSocketStreamer <https://github.com/jhu-saw/sawSocketStreamer>`__
     - Component to stream data from another component over a socket
   * - `sawTextToSpeech <https://github.com/jhu-saw/sawTextToSpeech>`__
     - Component to convert text to speech output (Windows, Linux, Mac)
   * - `sawUniversalRobot <https://github.com/jhu-saw/sawUniversalRobot>`__
     - Interface to Universal Robots via real-time scripting interface

The following components are **no longer actively maintained**:

.. list-table::
   :header-rows: 1
   :widths: 30 70

   * - Component
     - Description
   * - sawBarrett
     - Interface to Barrett Technology Whole Arm Manipulator (WAM) robot and components
   * - sawCANBus
     - Generic Controller Area Network (CAN) bus interfaces
   * - sawClaronMicronTracker
     - Interface to Claron Technology Micron optical tracking system
   * - sawCMUSphinx4
     - Interface to Sphinx4 speech recognition package
   * - `sawConstraintController <https://github.com/jhu-saw/sawConstraintController>`__
     - Constraint based controller
   * - `sawConstraintOptimizer <https://github.com/jhu-saw/sawConstraintOptimizer>`__
     - Constraint optimizer
   * - sawDataPlayer
     - Application to replay recorded multi-media data
   * - sawGLUTSimulator
     - GLUT-based simulator (simpler than sawOpenSceneGraph simulator)
   * - sawJR3ForceSensor
     - Interface to JR3 force sensor using Comedi
   * - sawMedtronicStealthlink
     - Interface to Medtronic Stealthstation via Stealthlink research interface (requires license and library from Medtronic Navigation)
   * - sawMicroScribeDigitizer
     - Interface to `Revware <http://www.revware.net>`__ MicroScribe digitizer device (requires Arm32Dll SDK from Revware)
   * - sawOpenAL
     - Interface to Open Audio Library
   * - sawOpenDynamicsEngine
     - Interface to Open Dynamics Engine (ODE) physics-based simulator; requires sawOpenSceneGraph
   * - sawOpenNI
     - Interface to Microsoft Kinect via OpenNI
   * - sawOpenSceneGraph
     - Interface to Open Scene Graph (OSG) visualization software (used for simulations)
   * - sawTrajectories
     - Various trajectory planners and generators (no hardware dependency)


cisst libraries description
===========================

Following are descriptions of some of the *cisst* libraries:

cisstCommon
-----------

(:doc:`FAQ </libraries/cisstCommon/faq>`, :doc:`Data Generator </libraries/cisstCommon/data-generator>`) Common infrastructure for the rest of the package such as logging, error and exception handling, class and object registries, search paths (``cmnSearchPath``), serialization and de-serialization (including ``cmnData`` / ``cmnDataJSON`` specializations for STL containers and Eigen types), and ``cisstDataGenerator``.

cisstInteractive
----------------

C++ classes and Python scripts for the cisst Interactive Research Environment (IRE), using the ``pybind11`` Python bindings (supporting wxPython, IPython, and embedded Jupyter kernels).

cisstOSAbstraction
------------------

Cross-platform wrappers for operating system utilities not covered by standard C++17: sockets (``osaSocket``, ``osaSocketServer``), serial ports (``osaSerialPort``), pipes (``osaPipeExec``), dynamic library loading (``osaDynamicLoader``), high-resolution stopwatches and ``std::chrono`` time/sleep helpers (``osaStopwatch``, ``osaTime``, ``osaSleep``), threaded log files, and thread signals/buddies (``osaThreadSignal``, ``osaThreadBuddy``). Standard C++17 primitives (``std::thread``, ``std::mutex``, ``std::chrono``) are used directly for threading, mutual exclusion, and clocks.

cisstMultiTask
--------------

(:doc:`Tutorial </libraries/cisstMultiTask/tutorial>`, :doc:`Concepts </libraries/cisstMultiTask/concepts>`, :doc:`Design </libraries/cisstMultiTask/design>`) cisstMultiTask supports multi-threaded programming with efficient, lock-free, and thread-safe data exchange. The task class contains a (periodic) thread, state table, and mechanisms for interaction. The design utilizes component-based software engineering concepts, where all interaction occurs via provided and required interfaces. Each provided interface contains commands and events that implement the functionalities provided by that interface.

cisstParameterTypes
-------------------

Standardized robotics data types (joint and Cartesian positions, velocities, forces/wrenches, operating states, camera/image frames, etc.) built on **Eigen3** types for linear algebra and 3D transforms, together with **EigenQt**-based Qt widgets in ``cisstParameterTypesQt``.

cisstRobot
----------

(:doc:`Overview </libraries/cisstRobot/index>`) Lightweight robotics utilities provided alongside **Orocos KDL** and **Eigen3**, including Eigen <-> KDL conversion and chain-loading helpers (``kdl_utilities.h``), standard and modified DH link kinematics and dynamics models (``robStandardDH``, ``robModifiedDH``, ``robLinkDynamics``), QR-based Jacobian utilities (``robJacobian``), and Reflexxes Type II trajectory generation (``robReflexxes``).

.. note::

   In ``cisst2``, ``cisstVector``, ``cisstVectorQt``, ``cisstNumerical``, ``cisstStereoVision``, ``cisstMesh``, and ``cisst3DUserInterface`` have been removed. Linear algebra, transforms, and numerical routines are now provided by **Eigen3**, Qt vector/plot widgets by **EigenQt**, and kinematics/dynamics solvers by **Orocos KDL**. See :doc:`Migrating to cisst2 </getting-started/migration-cisst2>` for details.

SAW components description
==========================

SAW components can be:

-  wrappers for existing devices (e.g., haptic device, 3D tracker, IMU, robot...)
-  wrappers for communication libraries (e.g., ROS, OpenIGTLink...)
-  logic components, e.g., low level controllers like PID

A SAW component is derived from ``mtsComponent`` and is defined by its *interfaces*, both *provided* and *required*. See cisstMultiTask :doc:`tutorial </libraries/cisstMultiTask/tutorial>` and :doc:`concepts </libraries/cisstMultiTask/concepts>`.

A well defined component can be:

-  dynamically loaded at runtime using simple configurations files
-  interfaced to ROS 1 with little or no code (see https://github.com/jhu-cisst/cisst-ros)
-  interfaced to OpenIGTLink with little or no code (see https://github.com/jhu-saw/sawOpenIGTLink)
-  integrated in a Qt application using cisst Qt widgets

To make sure components are inter-changeable, interfaces should be as standardized as possible and follow the `CRTK API <https://github.com/collaborative-robotics/documentation/wiki/Robot-API>`__.

Directories
-----------

Components are separated in different git repositories (see https://github.com/jhu-saw). Each repository will contain the following directories:

-  ``component``: this is the main directory for the component's code. The directory itself should have the following sub-directories:

   -  ``include/<component_name>``: component's declaration files, i.e. headers (``.h``)
   -  ``code``: component's implementation files (``.c``, ``.cpp``)

-  ``share`` (optional): examples of data or configurations files for the components
-  ``applications`` (optional): applications using or related to the component
-  ``examples`` (optional): examples using the component, usually just used to test or demonstrate the component's features
-  ``ros`` (optional): ROS 1 node for the component
-  ``igtl`` (optional): `OpenIGTLink <https://www.openigtlink.org>`__ based server to communicate with the component (using `sawOpenIGTLink <https://github.com/jhu-saw/sawOpenIGTLink>`__)
-  ``tests`` (optional): CppUnit based unit tests (see :doc:`cisst unit tests </development/testing/unit-tests>`)

Using a SAW component
---------------------

SAW components are all using *cisstMultiTask* interfaces. They need to be connected to other components, for example a top level component or application component. Such component can just be a GUI component. Many of the SAW components come with a simple example (see ``examples`` directory in the component's repository), usually just the device component and a GUI component (using `Qt <https://www.qt.io>`__).

Some components also have a ROS and/or OpenIGTLink "bridge". These executables usually instantiate a device component and connect it to a bridge. The bridge function is to send and convert data back and forth between the device's component and the corresponding middleware (i.e., ROS topics/services/tf2 or igtl sockets). Your application can then communicate with the device using the middleware and doesn't require to be compiled and linked against cisst/SAW.

Components can also be dynamically loaded and connected. There are two main ways to do this:

C++ dynamic loading
~~~~~~~~~~~~~~~~~~~

You can use the ``mtsComponentManager`` to load the component's shared library, dynamically create and configure an instance of the component's class and finally connect it to other components. This can also be performed using a JSON configuration file. The following example can be found in `sawSensablePhantom <https://github.com/jhu-saw/sawSensablePhantom>`__ ``/share/igtl``. The file ``manager-igtl-default.json`` contains the name of the shared library to load, the class name and parameter to use when instantiating the class (i.e., constructor parameter):

.. code:: json

   {
       "components":
       [
           {
               "shared-library": "sawOpenIGTLink",
               "class-name": "mtsIGTLCRTKBridge",
               "constructor-arg": {
                   "Name": "igtlBridge",
                   "Period": 0.01
               },
               "configure-parameter": "igtl-default.json"
           }
       ]
   }

The last parameter (``configure-parameter``) is the file used to configure the bridge. In this case, we are creating an OpenIGTLBridge for our device, a Sensable Phantom haptic device. Once the components are connected, the cisst/SAW program will be able to send data and receive commands over OpenIGTLink (mostly likely with `Slicer <https://www.slicer.org>`__). The configuration file format depends on the SAW component (see ``igtl-default.json`` in `sawSensablePhantom <https://github.com/jhu-saw/sawSensablePhantom>`__ ``/share``)

Python
~~~~~~

Using the *cisst* Python wrappers, it is also possible to dynamically load the component's library, and create and configure an instance of the component. Once the component is created, you can then create a Python proxy (acts like a bridge). The proxy will be created with an interface (*required interface*) that will match the component's interface (*provided interface*). Once the proxy is connected to the device's component, you can use Python to receive data and send commands to the device. You can find a *cisstMultiTask* Python example in `sawNDITracker <https://github.com/jhu-saw/sawNDITracker>`__ ``/examples/mainPython.py``. The main commands used are:

-  ``services.Load``: load the component's shared library
-  ``services.ComponentCreate``: dynamically create the component
-  ``component.Configure``: configure the component
-  ``controller = proxy.AddInterfaceRequiredAndConnect``: create the matching interface and connect it. Once this is done, the Python object ``controller`` can use the commands provided by the device's component (in this example, ``Connect``, ``Beep``, ``ToggleTracking``...)
