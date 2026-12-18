Configuring *cisst* for Python
==============================

In ``cisst2``, Python bindings are built with **pybind11** (replacing SWIG). To build and use the *cisst/SAW* Python bindings, you will need:

-  Python 3 (interpreter and development headers)
-  NumPy
-  ``pybind11`` (e.g. ``pybind11-dev`` on Ubuntu, ``brew install pybind11`` on macOS, or ``pip install pybind11`` on Windows)

Once you have installed the prerequisites, enable the following option during CMake configuration:

-  ``CISST_HAS_PYTHON``: ``ON`` (this automatically forces ``CISST_BUILD_SHARED_LIBS`` to ``ON`` and ensures ``cmnThrow`` / ``CMN_ASSERT`` throw C++ exceptions so they translate cleanly to Python exceptions)

Optionally, set ``CISST_PYTHON_VERSION_REQUIRED`` (e.g. ``3.12``) if you want CMake to require an exact Python version. On Windows, if ``pybind11`` was installed via ``pip``, pass ``-Dpybind11_DIR=$(python -m pybind11 --cmakedir)`` to CMake.

When configuration succeeds, CMake resolves the standard ``FindPython`` and ``pybind11`` variables (such as ``Python_EXECUTABLE``, ``Python_INCLUDE_DIRS``, ``Python_LIBRARIES``, ``Python_NumPy_INCLUDE_DIRS``, and ``pybind11_DIR``).

Available Python Modules
========================

Each wrapped library defines its pybind11 bindings under ``<library>/codePython/``:

-  ``cisstCommonPython``
-  ``cisstOSAbstractionPython``
-  ``cisstMultiTaskPython``
-  ``cisstParameterTypesPython``
-  ``cisstRobotPython``

Eigen matrices, vectors, and transforms (including ``Eigen::Isometry3d`` and ``Eigen::Transform`` via cisst's pybind11 geometry casters) convert automatically to and from NumPy arrays.

Using the *cisst* Python Bindings
=================================

Before importing any *cisst* Python modules, make sure your environment paths (``PYTHONPATH`` and dynamic library paths) are set properly. See :doc:`compiling and running cisst/SAW </getting-started/compiling>` (for example, ``source cisstvars.sh`` on Unix or ``. .\cisstvars.ps1 Release`` on Windows).

Once your environment is set up, start Python (or ``ipython``):

.. code:: python

   import numpy as np
   import cisstCommonPython
   import cisstParameterTypesPython as prm

   # Inspect registered cisst classes
   reg = cisstCommonPython.cmnClassRegister.Instance()
   print(reg.ToString())

   # Eigen transforms map directly to 4x4 NumPy arrays
   goal = np.eye(4)
   goal[:3, 3] = [0.1, 0.2, 0.3]
   pos = prm.prmPositionCartesianSet()
   pos.SetGoal(goal)
   print(pos.GetGoal())

Writing New Python Bindings
===========================

For developers adding Python bindings to a library or SAW component:

-  Use the CMake function ``cisst_add_pybind11_module`` (see :doc:`CMake for cisst </development/cmake>`) to declare a pybind11 extension module target.
-  Types generated from ``.cdg`` files by ``cisst_data_generator`` automatically produce pybind11 binding sources in ``${PREFIX}_CISST_DG_PYTHON_SRCS`` (via ``cisstDataGenerator --python-file``), which can be passed directly in the ``SOURCES`` list of ``cisst_add_pybind11_module``.
-  Python unit tests live under ``<library>/testsPython/`` and can be run with ``ctest -R '^Python:' --output-on-failure``.
