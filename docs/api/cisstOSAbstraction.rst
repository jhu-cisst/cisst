cisstOSAbstraction API
======================

``cisstOSAbstraction`` provides cross-platform OS utilities not covered by
standard C++17: sockets, serial ports, pipes, dynamic library loading,
stopwatches, ``std::chrono`` time/sleep helpers, and real-time thread
buddies/signals. Standard C++17 ``std::thread``, ``std::mutex``, and
``std::chrono`` are used directly for threading, mutual exclusion, and clocks.

Key classes
-----------

.. doxygenclass:: osaThreadBuddy
   :project: cisst
   :members:

.. doxygenclass:: osaSocket
   :project: cisst
   :members:

.. doxygenclass:: osaSocketServer
   :project: cisst
   :members:

.. doxygenclass:: osaSerialPort
   :project: cisst
   :members:

.. doxygenclass:: osaStopwatch
   :project: cisst
   :members:

.. doxygenclass:: osaDynamicLoader
   :project: cisst
   :members:
