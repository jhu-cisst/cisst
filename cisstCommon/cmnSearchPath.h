// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-04-18
//
// Copyright (c) 2005-2023 Johns Hopkins University

/*!
  \file
  \brief Declaration of cmnSearchPath
  \ingroup cisstCommon
*/
#pragma once

#ifndef _cmnSearchPath_h
#define _cmnSearchPath_h

#include <cisstCommon/cmnPortability.h>
#include <cisstCommon/cmnLog.h>

#include <filesystem>
#include <string>
#include <list>
#include <iostream>

// Always the last cisst include
#include <cisstCommon/cmnExport.h>

/*!  \brief Search path to find a file.  This class contains a list of
  directories used to locate a file.

  \ingroup cisstCommon

  The directories can be added either at the head or the tail of the
  list.  This class doesn't check weither the directories in the path
  actually exist, mostly to allow a portable program (e.g. one program
  can add both "/usr/local/bin" and "C:\Program Files").

  Most functions are overload to accept both std::filesystem::path or
  std::string,  the std::string overload assumes UTF8 encoding and does
  a safe conversion to the native filepath encoding (e.g. UTF16) on
  Windows, versus the implicit std::string to std::filesystem::path
  conversion, which will garble UTF8 strings on Windows.
*/

class CISST_EXPORT cmnSearchPath {

public:
    /*! Container used to store the directories. */
    typedef std::list<std::filesystem::path> ContainerType;

    /*! STL like iterators. */
    //@{
    typedef ContainerType::iterator iterator;
    typedef ContainerType::const_iterator const_iterator;
    //@}

private:
    ContainerType Paths;

public:
    enum class Position {
        HEAD,
        TAIL
    };

    /*! Create an empty search path */
    cmnSearchPath();

    /*! Create a search path from a std::filesystem::path */
    cmnSearchPath(const std::filesystem::path& path);

    /*! Create a search path from a string */
    cmnSearchPath(const std::string& path);

    /*! Set the path from a std::filesystem::path. */
    void Set(const std::filesystem::path& path);

    /*! Set the path from a string. */
    void Set(const std::string& path);

    /*! Add a directory to the path. */
    void Add(const std::string& path, Position position = Position::HEAD);
    void Add(const std::filesystem::path& path, Position position = Position::HEAD);

    /*! Add one or more directories to the path using an environment variable. */
    bool AddFromEnvironment(const std::string& variableName, Position position = Position::HEAD);

    /*! Add path relative to the CISST_ROOT environment variable.
      This can be useful to find shared libraries.  To find data
      files, use AddRelativeToCisstShare. */
    bool AddRelativeToCisstRoot(const std::filesystem::path& relativePath, Position position = Position::HEAD);
    bool AddRelativeToCisstRoot(const std::string& relativePath, Position position = Position::HEAD);

    /*! Add path relative to the shared cisst directory,
      i.e. CISST_ROOT/share/cisst-<version>. */
    bool AddRelativeToCisstShare(const std::filesystem::path& relativePath, Position position = Position::HEAD);
    bool AddRelativeToCisstShare(const std::string& relativePath, Position position = Position::HEAD);

    /*! Find the full name for a given file.
      \return The full path including the filename or an empty string.
    */
    std::filesystem::path Find(const std::filesystem::path& filename) const;
    std::filesystem::path Find(const std::string& filename) const;

    /*! Find the full name for a given file using all directories in
      path as well as given "sub directory" in each directory.  E.g if
      the path contains /bin and /usr/bin and the sub-directory
      provided is "Release", the full search path if /bin/Release,
      /bin, /usr/bin/Release, /usr/bin.  One can also #include
      <cisstBuildType.h> which defines the string CISST_BUILD_SUFFIX.

      \return The full path including the filename or an empty string.
    */
    std::filesystem::path FindWithSubdirectory(
        const std::string& filename,
        const std::string& subdirectory
    ) const;

    /*! Remove the first occurence of a directory from the search list. */
    bool Remove(const std::filesystem::path& directory);
    bool Remove(const std::string& directory);

    /*! Indicates if a given directory is in the search list. */
    bool Has(const std::filesystem::path& directory) const;
    bool Has(const std::string& directory) const;

    /*! Write the path to a stream. */
    std::string HumanReadable(void) const;

    /*! Get CISST_ROOT from the environment variable */
    static bool GetCisstRoot(std::filesystem::path& result);

    /*! Get cisst shared directory based on CISST_ROOT from the
      environment variable */
    static bool GetCisstShare(std::filesystem::path& result);

    /*! Construct the shared library name based on OS prefix and
      suffix.  For example, the return value for "MyLib" would be
      "libMyLib.so" on most Unix systems and "MyLib.dll" on Windows.  Prefix
      and suffix are based on CMake and saved in cisstConfig.h. */
    static std::string SharedLibrary(const std::string & name) {
        return CISST_SHARED_LIBRARY_PREFIX + name + CISST_SHARED_LIBRARY_SUFFIX;
    }

    /*! Construct the executable name based on OS suffix.  For example,
      the return value for "MyProgram" would be "MyProgram" on most Unix
      systems and "MyProgram.exe" on Windows.  Suffix is based on CMake
      and saved in cisstConfig.h. */
    static std::string Executable(const std::string & name) {
        return name + CISST_EXECUTABLE_SUFFIX;
    }
};


inline std::ostream & operator<<(std::ostream & outputStream, const cmnSearchPath & path)
{
    return outputStream << path.HumanReadable();
}

template <>
struct fmt::formatter<cmnSearchPath> : fmt::formatter<std::string> {
    auto format(const cmnSearchPath & path, fmt::format_context & ctx) const {
        return fmt::formatter<std::string>::format(path.HumanReadable(), ctx);
    }
};


#endif // _cmnSearchPath_h
