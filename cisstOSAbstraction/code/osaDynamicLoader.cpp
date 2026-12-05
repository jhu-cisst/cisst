// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2007-01-16
//
// Copyright (c) 2007-2017 Johns Hopkins University

#include <cisstOSAbstraction/osaDynamicLoader.h>

#include <filesystem>
#include <string>

#include <cisstConfig.h>

#include <cisstCommon/cmnPortability.h>
#include <cisstCommon/cmnLogger.h>
#include <cisstCommon/cmnSearchPath.h>

#if (CISST_OS == CISST_WINDOWS)
#include <windows.h>
inline void *OpenLibrary(const wchar_t* libname)
       { return (void *)LoadLibraryW(libname); }
inline void CloseLibrary(void *handle)
       { FreeLibrary((HMODULE)handle); }
inline int GetTheError()
       { return GetLastError(); }

#else
// Everything else (hopefully) uses the dlopen interface. This is
// true for Linux and Mac OS X 10.3 or higher. For older Macs,
// the dlopen interface is available if the dlcompat package is installed.
#include <dlfcn.h>
inline void *OpenLibrary(const char *libname)
       { return dlopen(libname, RTLD_LAZY); }  // could be RTLD_NOW
inline void CloseLibrary(void *handle)
       { dlclose(handle); }
inline const char *GetTheError()
       { return dlerror(); }
#endif

bool osaDynamicLoader::Load(const std::filesystem::path& library_file)
{
    std::filesystem::path full_path;
    // if the file exists, use it as is...
    if (std::filesystem::exists(library_file)) {
        full_path = library_file;
    } else {
        // Add prefix + .so/.dll extension, append to path (which may be empty)
        std::string library_name = cmnSearchPath::SharedLibrary(pathToUTF8(library_file));
        full_path = pathFromUTF8(library_name);
    }

    handle = OpenLibrary(library_file.c_str());
    if (!handle) {
        CMN_LOG_INIT_ERROR << "osaDynamicLoader: cannot open library " << full_path << ", error = " << GetTheError() << std::endl;
        return false;
    }

#if (CISST_OS == CISST_WINDOWS)
    wchar_t module_name[MAX_PATH];
    GetModuleFileNameW((HMODULE)handle, (LPWSTR)module_name, MAX_PATH);
    std::filesystem::path module_path(module_name);
    CMN_LOG_INIT_VERBOSE << "osaDynamicLoader: loading " << pathToUTF8(module_path) << std::endl;
#else
    CMN_LOG_INIT_VERBOSE << "osaDynamicLoader: loading " << full_path << std::endl;
#endif
    return true;
}

void osaDynamicLoader::UnLoad()
{
    if (handle) {
        CloseLibrary(handle);
        handle = 0;
    }
}
