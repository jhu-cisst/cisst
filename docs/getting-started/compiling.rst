.. _compiling-cisst-and-saw:

Compiling cisst and SAW
=======================

The *cisst* libraries and *SAW* components require a **C++17** compiler and **CMake 3.16 or newer** for their build process; please check `www.cmake.org <http://www.cmake.org>`__. CMake is already available on most Linux distributions and can be installed using Homebrew or MacPorts on macOS. A binary installer for Windows is available on CMake's web site.

If you clone the ``cisst-saw.git`` repository, the main CMakeLists.txt is at the root of the source tree, i.e. at the same level as directories ``cisst`` and ``saw``.

To clone ``cisst`` and most of the ``saw`` components, use: ``sh git clone https://github.com/jhu-cisst/cisst-saw --recursive`` A new directory will be created (``cisst-saw``). This is the source directory CMake will need to start configuring cisst. CMake configures your build in multiple passes as some settings will change based on user preferences. Since the cisst libraries and saw components rely on numerous external libraries and device drivers, it is important to figure out what you really need. Trying to compile everything can be a very tedious task because you might have to download and install many external packages. Here are some important external packages and options.

.. _external-packages:

External packages
-----------------

-  **Eigen3** (required): replaces the removed ``cisstVector`` and ``cisstNumerical`` libraries for linear algebra and 3D transforms. Eigen 3.4 or newer (5.x supported) must be installed, e.g. ``sudo apt install libeigen3-dev``, ``brew install eigen``, or the vcpkg ``eigen3`` port. Use the same Eigen that Orocos KDL was built against.

-  **Orocos KDL** (required): required for kinematics and dynamics (``orocos_kdl``). On Ubuntu install ``liborocos-kdl-dev`` (or use the ROS 2 desktop packages), on macOS install ``orocos-kdl`` via Homebrew, and on Windows it is listed in ``vcpkg.json``.

-  **JsonCpp** (required) provides JSON serialization and configuration file support. Install it before configuring cisst with ``sudo apt install libjsoncpp-dev``, ``brew install jsoncpp``, or the ``jsoncpp`` port in ``vcpkg.json``. CMake requires the installed package to provide ``JsonCpp::JsonCpp``.

-  **spdlog** (required) provides logging and ``{fmt}`` string formatting (replaces the removed ``cmnLogger`` / ``CMN_LOG_*`` macros and ``cmnPrintf``). Install it before configuring cisst with ``sudo apt install libspdlog-dev``, ``brew install spdlog``, or the ``spdlog`` port in ``vcpkg.json``. CMake requires the installed package to provide ``spdlog::spdlog``.

-  **Qt** (recommended): some Qt widgets are provided with the cisst libraries as well as most examples with a GUI. If you don’t already have Qt installed and don’t intend to write a Qt application, you can leave ``CISST_HAS_QT`` as ``OFF``. On Linux, you should use your package manager to install Qt. On Windows and macOS, you can install Qt from their web site or via Homebrew (see also :doc:`install FAQ </getting-started/faq>`). Both Qt 5 and Qt 6 are supported; leaving ``CISST_QT_VERSION`` empty or ``AUTO`` prefers Qt 6 and falls back to Qt 5, or set ``CISST_QT_VERSION`` to ``6`` or ``5``.

-  **EigenQt** (required when ``CISST_HAS_QT=ON``): Qt builds use `jhu-cisst/eigen-qt <https://github.com/jhu-cisst/eigen-qt>`__, which replaces the removed ``cisstVectorQt`` library.
   CMake first looks for an installed ``EigenQt`` package (select one with ``EigenQt_DIR`` or ``CMAKE_PREFIX_PATH``).
   If EigenQt is missing, CMake fetches it by default. Set ``CISST_FETCH_EIGENQT=OFF`` to require an installed package. The source build uses cisst's Qt major version and shared/static setting, and is installed alongside cisst. Advanced options ``CISST_EIGENQT_GIT_REPOSITORY`` and ``CISST_EIGENQT_GIT_TAG`` select the source (the default revision is pinned); for a local checkout, set ``FETCHCONTENT_SOURCE_DIR_EIGENQT`` to its absolute path.

-  **QtNodes and Graphviz** (optional, for the Qt component viewer). In Qt builds, ``CISST_HAS_QTNODES`` and ``CISST_FETCH_QTNODES`` default to ``ON`` when ``pkg-config`` detects the Graphviz development libraries (``libgraphviz-dev`` on Ubuntu or ``graphviz`` on Homebrew). Otherwise both default to ``OFF``. CMake checks for an installed QtNodes package first. If fetching is enabled and the package is missing, CMake builds QtNodes with the same Qt major version and shared/static setting as cisst. ``CISST_QTNODES_GIT_REPOSITORY`` and ``CISST_QTNODES_GIT_TAG`` select the repository and pinned revision, or set ``FETCHCONTENT_SOURCE_DIR_QTNODES`` for a local checkout.

-  **Python, NumPy, and pybind11** (optional): most features from cisst and SAW can be used from a Python 3 interpreter. Python bindings are built with **pybind11** (replacing SWIG) and require Python 3 development libraries, NumPy, and ``pybind11``. Enable them by setting ``CISST_HAS_PYTHON=ON`` (which automatically enables ``CISST_BUILD_SHARED_LIBS=ON``). On Ubuntu install ``pybind11-dev python3-dev python3-numpy``; on macOS install ``pybind11`` via Homebrew and ``numpy`` via ``pip``; on Windows install ``numpy`` and ``pybind11`` via ``pip`` (see :doc:`Python documentation </development/python>` and :doc:`install FAQ </getting-started/faq>`).

-  **XML** (optional): cisst provides an XML wrapper (``cisstCommonXML``) which can rely on either LibXml2 or Qt5's QtXmlPatterns. LibXml2 is preferred since it supports reads and writes, works with both Qt 5 and Qt 6 (as well as non-Qt builds), and doesn't require a ``QApplication``. QtXML is only available when building with Qt 5. Use ``CISST_XML_LIB`` to select ``LibXml2`` or ``QtXML``. On Linux install ``libxml2-dev``, on macOS LibXml2 is available via the system or Homebrew, and on Windows ``libxml2`` is included in ``vcpkg.json`` (see also :doc:`install FAQ </getting-started/faq>`).

-  **CppUnit** is required when ``CISST_BUILD_TESTS=ON``. Install ``libcppunit-dev`` on Ubuntu or ``cppunit`` via Homebrew on macOS before configuring cisst. On Windows, ``vcpkg.json`` includes ``cppunit``. See also the :ref:`cisst install FAQ <getting-started-faq-cppunit>` and how to :doc:`run the tests </development/testing/unit-tests>`.

.. _cisst-cmake-options:

*cisst* CMake Options
---------------------

Assuming you're back in the directory where you cloned cisst-saw, create a build directory and start setting your options in CMake:

.. code:: bash

   mkdir build
   cd build 
   ccmake ../cisst-saw -DCMAKE_INSTALL_PREFIX=../install -DCMAKE_BUILD_TYPE=Release

You can replace ``ccmake`` by ``cmake-gui`` if you prefer a GUI.

Once you have decided which external packages to use and configured CMake, you will have to decide which parts of the cisst/saw code you want to compile:

-  You can turn ``ON``/``OFF`` each library using ``CISST_<library_name>``

-  All examples can be turned ``ON/OFF`` using ``CISST_BUILD_EXAMPLES``. If ``CISST_BUILD_EXAMPLES`` is turned ``ON``, you can use the CMake advanced options to select which examples should be compiled, library-by-library. If examples are available for a given library, the option will be ``CISST_<library-name>_EXAMPLES``.

-  Tests programs are treated as the examples, i.e. you can use ``CISST_BUILD_TESTS`` to control if any test should be compiled and then use the CMake advanced options to select which tests should be compiled, library-by-library. If tests are available for a given library, the option will be ``CISST_<library-name>_TESTS``.

-  All *saw* components can be turned ``ON/OFF`` using the option ``CISST_BUILD_SAW``.

-  ``SAW_BUILD_<component_name>`` options control which SAW component should be built. Most components have their own external dependencies (e.g. vendor’s SDK).

.. _building-using-colcon-for-ros2:

Building using colcon for ROS 2
-------------------------------

If you are using a computer with ROS 2 installed, you can compile the cisst libraries and SAW components using the `colcon build tool <https://colcon.readthedocs.io/>`__.

Install ROS 2
~~~~~~~~~~~~~

Instructions can be found on `docs.ros.org <https://docs.ros.org/>`__. We recommend the following LTS distributions:

-  Ubuntu 24.04: Jazzy Jalisco, https://docs.ros.org/en/jazzy/Installation.html
-  Ubuntu 22.04: Humble Hawksbill, https://docs.ros.org/en/humble/Installation.html

You will need standard ROS 2 and vcstool/colcon packages:

.. code:: bash

   sudo apt install python-is-python3 python3-vcstool python3-colcon-common-extensions python3-pykdl

You will also need standard Ubuntu and development packages:

.. code:: bash

   sudo apt install libxml2-dev libjsoncpp-dev libeigen3-dev liborocos-kdl-dev libgraphviz-dev pybind11-dev python3-dev python3-numpy libraw1394-dev libncurses5-dev qtcreator sox espeak cmake-curses-gui cmake-qt-gui git subversion libcppunit-dev libbluetooth-dev libhidapi-dev python3-pyudev

Initializing your ROS 2 workspace
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Create a workspace directory and retrieve the sources using `vcs` (vcstool) with the configuration files maintained in the `jhu-saw/vcs <https://github.com/jhu-saw/vcs>`__ repository. For example, for the dVRK:

.. code:: bash

   mkdir -p ~/ros2_ws/src
   cd ~/ros2_ws
   vcs import src --input https://raw.githubusercontent.com/jhu-saw/vcs/main/ros2-dvrk-main.vcs --recursive

Configure and build
~~~~~~~~~~~~~~~~~~~

For optimal performance, compile your code in Release mode using `colcon`:

.. code:: bash

   cd ~/ros2_ws
   # make sure you have sourced the system ROS 2 setup
   source /opt/ros/jazzy/setup.bash  # or /opt/ros/humble/setup.bash depending on your OS
   # build the workspace
   colcon build --cmake-args -DCMAKE_BUILD_TYPE=Release

Sourcing your workspace
~~~~~~~~~~~~~~~~~~~~~~~

After a successful build, you must source the installation setup file to make the compiled packages available in your current terminal:

.. code:: bash

   source ~/ros2_ws/install/setup.bash

If you want to automatically source the workspace setup when you log in, add the following lines at the end of your ``~/.bashrc`` file:

.. code:: sh

   # Source ROS 2 setup
   if [ -f ~/ros2_ws/install/setup.bash ]; then
     source ~/ros2_ws/install/setup.bash
   fi

If you're new to Unix, you can launch the text editor ``gedit`` with:

.. code:: sh

   gedit ~/.bashrc

To verify that your environment variables are set correctly after opening a new terminal, run:

.. code:: bash

   env | grep ROS

Maintaining multiple build configurations (optional)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Unlike ROS 1/catkin, `colcon` does not have built-in profiles. To maintain multiple build configurations (e.g., debug vs. release), you can either:

1. **Use separate workspaces:** You can maintain separate workspaces for different build types (e.g. `~/ros2_ws` and `~/ros2_ws_debug`) and build each with the appropriate build type arguments:

   .. code:: bash

      mkdir -p ~/ros2_ws_debug/src
      # clone/vcs import as needed, then build:
      colcon build --cmake-args -DCMAKE_BUILD_TYPE=Debug

2. **Use custom build/install directories in the same workspace:** You can build to different target directories using the `--build-base` and `--install-base` options:

   .. code:: bash

      # Build debug configurations
      colcon build --build-base build_debug --install-base install_debug --cmake-args -DCMAKE_BUILD_TYPE=Debug
      # Source debug build
      source install_debug/setup.bash

      # Build release configurations
      colcon build --build-base build_release --install-base install_release --cmake-args -DCMAKE_BUILD_TYPE=Release
      # Source release build
      source install_release/setup.bash

.. _using-cisst-and-saw:

Using cisst and saw
===================

.. _compiling-against-the-cisst-libraries:

Compiling against the cisst libraries
-------------------------------------

We strongly encourage using CMake.  See :ref:`cmake-for-cisst-users` for the
recommended current workflow.  The examples below provide additional detail
for projects using cisst libraries.

When building against the cisst libraries, specify the libraries your project
needs as components (for example, ``cisstCommon`` or ``cisstMultiTask``).
CMake loads the generated ``cisst-config.cmake``
configuration file using ``find_package``.  Require cisst 1.5 or newer and use
the imported ``cisst::`` targets to link your code.

``find_package (cisst 1.5 REQUIRED COMPONENTS cisstCommon cisstMultiTask)``
checks that these components were compiled.  Linking against a ``cisst::``
target automatically propagates its include directories, C++17 compile feature,
and nested/external library dependencies (such as Eigen3, Orocos KDL, Qt,
EigenQt, and QtNodes).

.. _cmakeliststxt-examples:

CMakeLists.txt examples
-----------------------

Simple example
~~~~~~~~~~~~~~

.. code:: cmake

   cmake_minimum_required (VERSION 3.16)
   project (myApplication)

   find_package (cisst 1.5 REQUIRED COMPONENTS cisstCommon cisstMultiTask)

   add_library (myLibrary libFile.cpp libFile.h)
   add_executable (myExecutable main.cpp)
   target_link_libraries (myExecutable PRIVATE
     myLibrary
     cisst::cisstCommon
     cisst::cisstMultiTask)

Using ``REQUIRED/COMPONENTS``
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In this example we demonstrate how to be a bit more specific and specify which libraries are needed.

.. code:: cmake

   # make a list of libraries and settings we will need
   set (REQUIRED_CISST_LIBRARIES cisstCommon cisstMultiTask)

   find_package (cisst 1.5 REQUIRED COMPONENTS ${REQUIRED_CISST_LIBRARIES})

   add_library (myLibrary libFile.cpp libFile.h)
   add_executable (myExecutable main.cpp)
   target_link_libraries (myExecutable PRIVATE
     myLibrary
     ${cisst_LIBRARIES})

More examples
~~~~~~~~~~~~~

Please note that all *cisst* examples come with their own ``CMakeLists.txt`` and can be copied to be compiled outside the *cisst* source tree. See more complex examples:

-  An example with Qt: `cisstCommon logger Qt example <https://github.com/jhu-cisst/cisst/blob/cisst2/cisstCommon/examples/LoggerQt/CMakeLists.txt>`__
-  An example with pybind11 and Python: `cisstInteractive pythonEmbedded example <https://github.com/jhu-cisst/cisst/blob/cisst2/cisstInteractive/examples/pythonEmbedded/CMakeLists.txt>`__ - please note the use of ``CISST_HAS_PYTHON`` and ``cisst_add_pybind11_module``

.. _compiling-against-the-saw-components:

Compiling against the saw components
------------------------------------

The *SAW* components use the conventional CMake approach:

-  Use ``find_package`` to find the CMake component configuration
-  Use ``<component-name>_INCLUDE_DIR`` with ``include_directories`` to set the include path
-  Use ``<component-name>_LIBRARY_DIR`` with ``link_directories`` to set the library path
-  Use ``<component-name>_LIBRARIES`` with ``target_link_libraries`` to make sure your target links against all required libraries.

For each component, the CMake settings should provide the paths and libraries for the wrapper itself as well as all its dependencies (except the cisst libraries). For example, since the component ``sawClaronMicronTracker`` requires some extra libraries provided by the vendor, the CMake variable ``sawClaronMicronTracker_LIBRARIES`` will list all vendor libraries. A typical CMakeLists.txt should first search for *cisst* and then all the required packages:

-  An example with a saw component and Qt: https://github.com/jhu-saw/sawNDITracker/blob/main/examples/CMakeLists.txt

.. _running-cisst-and-saw-programs:

Running *cisst* and *SAW* programs
==================================

Once you have compiled the *cisst* libraries and optionally some *SAW* components, you will very likely need to set some environment variables. This can be done manually or using one of the *cisst* provided option.

.. _environment-variables:

Environment variables
---------------------

The following environment variables might be needed to run your *cisst* applications properly:

-  ``CISST_ROOT``: this environment variable is required for most *cisst* based application to run properly. It is used in combination with ``cmnSearchPath`` to locate resource files at runtime (e.g. images, configuration files, loadable modules, ...). If you are running your programs against the build tree, this variable should contain the path ``<your_build_tree>/cisst``. If you are running your programs against an installed version of ``cisst``, ``CISST_ROOT`` should be the installation root (e.g. ``/usr/local``, ``c:/program files/cisst``, ...).
-  Path to executables: this variable is optional but convenient to start any *cisst* or *SAW* program.
-  If you are using a *cisst* build tree, it should contain ``<your_build_tree>/cisst/bin``. On Windows, you need to append the configuration name, i.e. ``Debug``, ``Release``, ``RelWithDebInfo`` or ``RelMinSize`` based on the configuration you have compiled and intend to use.
-  If you are using an installed version of *cisst*, the standard path should work for most Unix systems. For Windows, the path should contains ``<your_install_root>/bin``.
-  Path to libraries: this is important if you have compiled *cisst* using shared libraries. Different operating systems use different environment variables:
-  Windows uses ``PATH``
-  Unix in general uses ``LD_LIBRARY_PATH``
-  Mac OS uses ``DYLD_LIBRARY_PATH``
-  Python path: ``PYTHONPATH``, path to find the Python extension modules (``.so`` / ``.pyd``) and wrapper ``.py`` files built with pybind11.

.. _available-tools:

Available tools
---------------

Unix
~~~~

All generated scripts are found in the *cisst* build tree.

-  sh, bash, and zsh support ``cisstvars.sh``. Load it with ``. /path/to/cisstvars.sh``. Bash and zsh also support ``source /path/to/cisstvars.sh``. Sourcing sets the environment in the current shell. Running ``sh cisstvars.sh`` sets it only in a child shell that exits when the script finishes.
-  csh and tcsh: load the script ``cisstvars.csh`` using "``source cisstvars.csh``". Note that ``source`` is not equivalent to ``csh cisstvars.csh`` which would set the variables in a new shell instead of the current one.

Both scripts will set ``CISST_ROOT`` and update the paths to find executables, dynamic libraries and Python files.

Windows
~~~~~~~

On Windows, we offer two different approaches:

-  Using generated shell scripts: ``cisstvars.bat`` (for Command Prompt), ``cisstvars.ps1`` (for PowerShell, invoked as ``. .\cisstvars.ps1 Release``), and optionally ``visual-studio-<config>.bat``. The ``cisstvars`` scripts take a parameter indicating which build configuration to use, i.e. ``Debug``, ``Release``, ... For example, ``cisstvars.bat Debug`` or ``. .\cisstvars.ps1 Release``. During configuration, we also generate four scripts if the CMake generator is Visual Studio, ``visual-studio-<config>.bat``. These scripts will do the following:
-  Set the environment variables for Visual Studio
-  Set the environment variables for *cisst* for a given configuration.
-  Start Visual Studio in this shell. Once Visual Studio is started, it is **important** to set the configuration to match the script name, i.e. if the script used was ``visual-studio-Release.bat``, use the build configuration ``Release``.
-  Add some environment variables using the registry. To do so, in CMake, you can turn the flag ``CISST_PATH_REGISTER``. This is an advanced variable. Please note that once this flag is set, it will modify your user settings and these settings will apply system wide. If you are using multiple copies of *cisst* this might lead to some confusion! When this option is turned on, it will create the following environment variables:
-  ``CISST_PATH``, path to executables and dynamic libraries. This variable can then be used to extend your own path, i.e. set ``PATH`` to whatever it contains followed by ``;%CISST_PATH%``
-  ``CISST_PYTHONPATH``, path to Python files. As for ``CISST_PATH``, this variable can be added to your existing ``PYTHONPATH`` by appending ``;%CISST_PYTHONPATH%``
-  ``CISST_ROOT``

To summarize, the first method is recommended if you are likely to use different versions of *cisst* on a single computer while the second method is recommended if you plan to use a single version of *cisst*.
