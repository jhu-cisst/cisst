// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2005-04-18
//
// Copyright (c) 2005-2025 Johns Hopkins University

#include <cisstCommon/cmnSearchPath.h>

cmnSearchPath::cmnSearchPath() {}

cmnSearchPath::cmnSearchPath(const std::filesystem::path& path) {
    Set(path);
}

cmnSearchPath::cmnSearchPath(const std::string& path) : cmnSearchPath(pathFromUTF8(path)) {}


/* On Windows, paths in a environment variable are separated by ';',
   while UNIX-like separates with ':'*/
std::list<std::filesystem::path> splitEnvVar(const std::string& value) {
    std::list<std::filesystem::path> paths;
    std::stringstream ss(value);
    std::string item;

#if (CISST_OS == CISST_WINDOWS)
    char delimiter = ';';
#else
    char delimiter = ':';
#endif

    while (std::getline(ss, item, delimiter)) {
        if (!item.empty()) {
            paths.push_back(pathFromUTF8(item));
        }
    }

    return paths;
}


void cmnSearchPath::Set(const std::filesystem::path& path) {
    Paths.clear();
    Add(path);
}


void cmnSearchPath::Set(const std::string& path) {
    Set(pathFromUTF8(path));
}


void cmnSearchPath::Add(const std::filesystem::path& path, Position position) {
    cmnLog::Logger()->debug("Adding \"{}\" at the {}",
                          path, ((position == Position::HEAD) ? "beginning" : "end"));
    const_iterator iter = (position == Position::HEAD) ? Paths.begin() : Paths.end();
    Paths.insert(iter, path);
    cmnLog::Logger()->debug("Path is now set to: {}", HumanReadable());
}


void cmnSearchPath::Add(const std::string& path, Position position) {
    Add(pathFromUTF8(path), position);
}


bool cmnSearchPath::AddFromEnvironment(const std::string& variableName, Position position) {
    cmnLog::Logger()->debug("Adding path defined by the environment variable \"{}\" at the {}",
                          variableName, ((position == Position::HEAD) ? "beginning" : "end"));
    std::filesystem::path variable;
#if (CISST_OS == CISST_WINDOWS)
    const wchar_t* value = _wgetenv(pathFromUTF8(variableName).c_str());
#else
    const char* value = getenv(variableName.c_str());
#endif

    if (value) {
        variable = std::filesystem::path(value);
    } else {
        cmnLog::Logger()->error("The environment variable \"{}\" doesn't seem to be defined", variableName);
        return false;
    }

    const auto paths = splitEnvVar(pathToUTF8(value));
    for (const auto& path : paths) {
        Add(path, position);
    }

    return true;
}


bool cmnSearchPath::AddRelativeToCisstRoot(const std::filesystem::path& relativePath, Position position) {
    cmnLog::Logger()->debug("Adding path \"{}\" relative to CISST_ROOT at the {}",
                          relativePath, ((position == Position::HEAD) ? "beginning" : "end"));
    std::filesystem::path path;
    if (!cmnSearchPath::GetCisstRoot(path)) {
        cmnLog::Logger()->error("AddRelativeToCisstRoot: the environment variable \"CISST_ROOT\" doesn't seem to be defined");
        return false;
    }
    path = path / relativePath;
    Add(path, position);
    return true;
}


bool cmnSearchPath::AddRelativeToCisstRoot(const std::string& relativePath, Position position) {
    return AddRelativeToCisstRoot(pathFromUTF8(relativePath), position);
}


bool cmnSearchPath::AddRelativeToCisstShare(const std::filesystem::path& relativePath, Position position) {
    cmnLog::Logger()->debug("Adding path \"{}\" relative to CISST_ROOT/share/cisst-{}.{}/ at the {}",
                          relativePath, cisst_VERSION_MAJOR, cisst_VERSION_MINOR,
                          ((position == Position::HEAD) ? "beginning" : "end"));
    std::filesystem::path path;
    if (!cmnSearchPath::GetCisstShare(path)) {
        cmnLog::Logger()->error("AddRelativeToCisstShare: the environment variable \"CISST_ROOT\" doesn't seem to be defined");
        return false;
    }

    path = path / relativePath;
    Add(path, position);
    return true;
}


bool cmnSearchPath::AddRelativeToCisstShare(const std::string& relativePath, Position position) {
    return AddRelativeToCisstShare(pathFromUTF8(relativePath), position);
}


std::filesystem::path cmnSearchPath::Find(const std::filesystem::path& filename) const
{
    return FindWithSubdirectory(pathToUTF8(filename), "");
}


std::filesystem::path cmnSearchPath::Find(const std::string& filename) const
{
    return Find(pathFromUTF8(filename));
}


std::filesystem::path cmnSearchPath::FindWithSubdirectory(
    const std::string& filename,
    const std::string& subdirectory
) const
{
    std::filesystem::path path = pathFromUTF8(filename);

    if (filename.empty()) {
        cmnLog::Logger()->warn("FindWithSubdirectory called with empty filename");
        return path;
    }

    // first check if this file exists as absolute path
    if (path.is_absolute()
        && std::filesystem::exists(path)) {
        cmnLog::Logger()->debug("Found \"{}\", it seems to be a valid absolute file name", filename);
        return path;
    }

    std::filesystem::path fullName("");
    bool found = false;
    for (const auto& location : Paths) {
        if (subdirectory != "") {
            fullName = location / subdirectory / path;
            if (std::filesystem::exists(fullName)) {
                found = true;
                break;
            }
        }
        fullName = location / path;
        if (std::filesystem::exists(fullName)) {
            found = true;
            break;
        }
    }

    if (!found) {
        cmnLog::Logger()->warn("Couldn't find file \"{}\" in path {}", filename, HumanReadable());
        return "";
    }

    cmnLog::Logger()->debug("Found \"{}\" in path {}", fullName, HumanReadable());
    return fullName;
}


bool cmnSearchPath::Remove(const std::filesystem::path& directory) {
    iterator iter;
    iter = std::find(Paths.begin(), Paths.end(), directory);
    if (iter != Paths.end()) {
        Paths.erase(iter);
        cmnLog::Logger()->debug("Directory {} found and removed from current path. Path is now set to: {}",
                              directory, HumanReadable());
        return true;
    }
    cmnLog::Logger()->debug("Directory {} not found in current path.", directory);
    return false;
}


bool cmnSearchPath::Remove(const std::string& directory) {
    return Remove(pathFromUTF8(directory));
}


bool cmnSearchPath::Has(const std::filesystem::path& directory) const {
    const_iterator iter;
    iter = std::find(Paths.begin(), Paths.end(), directory);
    if (iter != Paths.end()) {
        return true;
    }
    return false;
}

bool cmnSearchPath::Has(const std::string& directory) const {
    return Has(pathFromUTF8(directory));
}

std::string cmnSearchPath::HumanReadable(void) const {
    std::ostringstream outputStream;
    const size_t size = Paths.size();
    const_iterator iter = Paths.begin();
    for (size_t index = 0; index < size; index++) {
        outputStream << pathToUTF8(*iter);
        if (index < (size - 1)) {
            outputStream << ";";
        }
        iter++;
    }
    return outputStream.str();
}


bool cmnSearchPath::GetCisstRoot(std::filesystem::path& result)
{
#if (CISST_OS == CISST_WINDOWS)
    #include <wchar.h>
    const wchar_t* value = _wgetenv(L"CISST_ROOT");
    if (!value) { return false; }

    result = std::filesystem::path(value);
    return true;
#else
    const char* value = getenv("CISST_ROOT");
    if (!value) { return false; }

    result = std::filesystem::path(value);
    return true;
#endif
}


bool cmnSearchPath::GetCisstShare(std::filesystem::path& result)
{
    std::filesystem::path root;
    if (!cmnSearchPath::GetCisstRoot(root)) { return false; }

    std::stringstream dir_name;
    dir_name << "cisst-" << cisst_VERSION_MAJOR << "." << cisst_VERSION_MINOR;

    result = root / "share" / dir_name.str();
    return true;
}
