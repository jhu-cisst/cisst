What does ``CMN_DECLARE_SERVICES`` do? And ``CMN_IMPLEMENT_SERVICES``?
======================================================================

Objects derived from ``cmnRegisteredObject`` that require class registration (such as data types derived from ``mtsGenericObject`` or dynamically created ``mtsComponent`` plugins) use these macros. The base class ``cmnRegisteredObject`` defines pure virtual ``Services()`` methods that these macros declare and implement consistently. When and where to use them:

-  ``CMN_DECLARE_SERVICES`` should be used in the class declaration, e.g.

   .. code:: c++

        // in file aDerivedClass.h
        class aDerivedClass: public cmnRegisteredObject
        {
            CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION);
          protected:
             ...
        };

-  The parameter can be ``CMN_NO_DYNAMIC_CREATION``, ``CMN_DYNAMIC_CREATION``, ``CMN_DYNAMIC_CREATION_SETNAME``, or ``CMN_DYNAMIC_CREATION_ONEARG``. Any option except ``CMN_NO_DYNAMIC_CREATION`` enables dynamic creation of an object using the class name provided as a string (object factory pattern). Dynamic creation is used for deserialization (data objects) and dynamic loading of ``mtsComponent`` plugins.

   -  ``CMN_DYNAMIC_CREATION``: class must define an accessible (public) default constructor and copy constructor.
   -  ``CMN_DYNAMIC_CREATION_SETNAME``: class must define a public default constructor and ``SetName`` method (legacy, not recommended).
   -  ``CMN_DYNAMIC_CREATION_ONEARG``: class must define a public constructor that takes one parameter, passed as a ``const`` reference.

-  ``CMN_DECLARE_SERVICES_INSTANTIATION`` should be used in the header file right after the class declaration:

   .. code:: c++

         class aDerivedClass: public cmnRegisteredObject
         {
             CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION);
           protected:
             ...
         };
         CMN_DECLARE_SERVICES_INSTANTIATION(aDerivedClass);

-  ``CMN_IMPLEMENT_SERVICES`` (or ``CMN_IMPLEMENT_SERVICES_DERIVED`` or ``CMN_IMPLEMENT_SERVICES_DERIVED_ONEARG``) should be placed in your definition file, e.g.:

   .. code:: c++

         // in file aDerivedClass.cpp
         CMN_IMPLEMENT_SERVICES(aDerivedClass);

-  ``CMN_IMPLEMENT_SERVICES_DERIVED`` and ``CMN_IMPLEMENT_SERVICES_DERIVED_ONEARG`` both take the base class as the second parameter. This is typically used when knowledge of the class hierarchy is important (e.g., for components in ``cisstMultiTask``).
-  ``CMN_IMPLEMENT_SERVICES_DERIVED_ONEARG`` (defined in ``cisstMultiTask``) takes the constructor argument type as its third parameter.

To use these macros, include:

.. code:: c++

   #include <cisstCommon/cmnRegisteredObject.h>
   #include <cisstCommon/cmnClassServices.h>
   #include <cisstCommon/cmnClassRegisterMacros.h>

What is ``CISST_EXPORT``?
=========================

Export a symbol for a DLL.

This macro is used only for the creation of Windows DLLs with Visual C++. On all other operating systems or compilers, this macro does nothing.

With Windows and Microsoft VC++, whenever someone needs to create a DLL, the macro expands as ``_declspec(dllexport)``. To specify that the file is used to create a DLL, the preprocessor must have ``<library>_EXPORTS`` defined. This value is set automatically for each library by CMake if a DLL is to be compiled.

Usage: Append macros to declare exported variables, functions and classes:

-  A global variable in a header file:

   .. code:: c++

         extern CISST_EXPORT myType myVariable;

-  A global function in a header file:

   .. code:: c++

         CISST_EXPORT myType functionName(..);

-  A class in a header file:

   .. code:: c++

         class CISST_EXPORT className { ... };

-  For a templated class or method with inlined code only, do not use ``CISST_EXPORT``
-  For a template class with no inlined code at all, use ``CISST_EXPORT`` for the class declaration
-  For a class mixing inlined and non inlined code, use ``CISST_EXPORT`` for the declarations of the non inlined code only

When one needs to use an existing DLL, the macro must expand as ``_declspec(dllimport)``. To do so, the preprocessor must have ``CISST_DLL`` defined. Again, using CMake, this is automatically set.

How does logging (``spdlog`` / ``cmnLog``) work?
==================================================

In ``cisst2``, logging uses `spdlog <https://github.com/gabime/spdlog>`__ and ``{fmt}`` string formatting, managed centrally by ``cmnLog`` in ``<cisstCommon/cmnLog.h>``. The legacy ``cmnLogger``, ``CMN_LOG_*`` macros, ``cmnLogLoD``, multiplexer streambufs, and ``cmnPrintf`` have been removed.

All cisst loggers share a single thread-safe distribution sink (``spdlog::sinks::dist_sink_mt``). By default, ``cmnLog`` attaches a file sink writing to ``cisstLog.txt`` (disable before initialization with ``cmnLog::SetDefaultLogFileName("")`` or detach at runtime with ``cmnLog::HaltDefaultLog()``). Additional sinks such as colorized ``stderr``/``stdout``, arbitrary ``std::ostream`` targets, or the Qt logger widget (``cmnLoggerQtWidget``, enabled via ``-L``) can be attached at any time.

Writing log messages
--------------------

No macros are required. Log messages use standard ``spdlog`` levels (``trace``, ``debug``, ``info``, ``warn``, ``err``, ``critical``, ``off``):

-  Inside a ``cmnRegisteredObject`` or ``mtsComponent`` subclass, use ``this->Logger()``. On ``mtsComponent``, each component instance has its own named logger (e.g. ``"PSM1"``, ``"PSM2"``, ``"IO"``), allowing per-instance filtering:

   .. code:: c++

      this->Logger()->error("Configure: can't find file \"{}\"", filename);
      this->Logger()->debug("SetPosition: joint {} = {:.4f}", idx, pos);

-  Inside free functions or standalone classes, use ``cmnLog::Logger()``:

   .. code:: c++

      cmnLog::Logger()->warn("Invalid value: {}", myVariable);

-  ``Eigen`` matrices/vectors/quaternions/transforms, ``cmnRegisteredObject`` subclasses (via ``HumanReadable()``), and ``std::filesystem::path`` can be formatted directly with ``{}``.

Configuring levels and sinks
----------------------------

.. code:: c++

   // Set default level for all loggers
   cmnLog::SetLevel(spdlog::level::info);
   // Log warnings and errors to stderr
   cmnLog::AddStdErr(spdlog::level::warn);
   // Set the default cisstLog.txt sink threshold
   cmnLog::SetDefaultLogFileLevel(spdlog::level::trace);
   // Increase verbosity for a single component instance
   cmnLog::SetLoggerLevel("PSM1", spdlog::level::debug);
   // Or for all loggers whose name contains a substring
   cmnLog::SetLoggerLevelMatching("PSM", spdlog::level::debug);
   // Flush and detach sinks cleanly before exit
   cmnLog::Shutdown();

Formatting strings with ``fmt::format``
---------------------------------------

``<cisstCommon/cmnLog.h>`` exposes ``fmt::format`` (the C++17 precursor to C++20 ``std::format``), replacing ``cmnPrintf``:

.. code:: c++

   double myVar = 7.4728;
   std::string msg = fmt::format("myVar: {:.3f} ({:08.2f})", myVar, myVar);

Streaming adapter (``cmnLogStreambuf``)
---------------------------------------

When passing an ``std::ostream`` to an external library (for example ``Amp1394``), use ``cmnLogStreambuf`` to buffer lines and forward each complete line atomically to a ``spdlog::logger``:

.. code:: c++

   auto streambuf = std::make_unique<cmnLogStreambuf>(this->Logger(), spdlog::level::info);
   std::ostream messageStream(streambuf.get());

What is the ``cmnClassRegister``?
=================================

Main register for classes.

This class handles the registration of classes derived from ``cmnRegisteredObject``. Registration enables dynamic object creation by class name (for deserialization of data objects and dynamic loading of ``mtsComponent`` plugins). Registration requires ``CMN_DECLARE_SERVICES`` (or ``CMN_DECLARE_SERVICES_EXPORT``), ``CMN_DECLARE_SERVICES_INSTANTIATION`` (or ``CMN_DECLARE_SERVICES_INSTANTIATION_EXPORT``), and ``CMN_IMPLEMENT_SERVICES`` (or ``CMN_IMPLEMENT_SERVICES_TEMPLATED``).

What is the ``cmnObjectRegister``?
==================================

The object register allows registering named ``cmnRegisteredObject`` instances in a global singleton so they can be retrieved by name from anywhere (for example, between threads or from an embedded Python interpreter).
