/* -*- Mode: C++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*-    */
/* ex: set filetype=cpp softtabstop=4 shiftwidth=4 tabstop=4 cindent expandtab: */

/*
  Author(s):  Anton Deguet
  Created on: 2026-11-17

  (C) Copyright 2005-2026 Johns Hopkins University (JHU), All Rights Reserved.

--- begin cisst license - do not edit ---

This software is provided "as is" under an open source license, with
no warranty.  The complete license can be found in license.txt and
http://www.cisst.org/cisst/license.txt.

--- end cisst license ---
*/

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/stl/filesystem.h>

#include <sstream>

#include <cisstCommon/cmnRegisteredObject.h>
#include <cisstCommon/cmnClassServicesBase.h>
#include <cisstCommon/cmnClassRegister.h>
#include <cisstCommon/cmnObjectRegister.h>
#include <cisstCommon/cmnLog.h>
#include <cisstCommon/cmnSearchPath.h>
#include <cisstCommon/cmnJointType.h>

namespace py = pybind11;

void cdgBind_cisstCommon_cmnJointType(py::module & m);

PYBIND11_MODULE(cisstCommonPython, m)
{
    m.doc() = "pybind11 bindings for cisstCommon";

    py::class_<cmnRegisteredObject>(m, "cmnRegisteredObject")
        .def("Services", &cmnRegisteredObject::Services, py::return_value_policy::reference)
        .def("HumanReadable", &cmnRegisteredObject::HumanReadable)
        .def("__str__", &cmnRegisteredObject::HumanReadable)
        .def("__repr__", &cmnRegisteredObject::HumanReadable);

    py::class_<cmnClassServicesBase>(m, "cmnClassServicesBase")
        .def("GetName", &cmnClassServicesBase::GetName)
        .def("GetSize", &cmnClassServicesBase::GetSize)
        .def("__str__", &cmnClassServicesBase::GetName)
        .def("Create", py::overload_cast<>(&cmnClassServicesBase::Create, py::const_), py::return_value_policy::take_ownership)
        .def("Delete", &cmnClassServicesBase::Delete);

    py::class_<cmnClassRegister, std::unique_ptr<cmnClassRegister, py::nodelete>>(m, "cmnClassRegister")
        .def_static("Instance", &cmnClassRegister::Instance, py::return_value_policy::reference)
        .def_static("FindClassServices", py::overload_cast<const std::string &>(&cmnClassRegister::FindClassServices),
                    py::return_value_policy::reference)
        .def_static("Create", py::overload_cast<const std::string &>(&cmnClassRegister::Create),
                    py::return_value_policy::take_ownership)
        .def("__iter__", [](const cmnClassRegister & reg) {
            return py::make_iterator(reg.begin(), reg.end());
        }, py::keep_alive<0, 1>())
        .def("ToString", [](const cmnClassRegister & reg) {
            std::ostringstream oss;
            reg.ToStream(oss);
            return oss.str();
        })
        .def("__str__", [](const cmnClassRegister & reg) {
            std::ostringstream oss;
            reg.ToStream(oss);
            return oss.str();
        });

    py::class_<cmnObjectRegister, std::unique_ptr<cmnObjectRegister, py::nodelete>>(m, "cmnObjectRegister")
        .def_static("Instance", &cmnObjectRegister::Instance, py::return_value_policy::reference)
        .def_static("Register", &cmnObjectRegister::Register)
        .def_static("Remove", &cmnObjectRegister::Remove)
        .def_static("FindObject", &cmnObjectRegister::FindObject, py::return_value_policy::reference)
        .def("__iter__", [](const cmnObjectRegister & reg) {
            return py::make_iterator(reg.begin(), reg.end());
        }, py::keep_alive<0, 1>())
        .def("ToString", [](const cmnObjectRegister & reg) {
            std::ostringstream oss;
            reg.ToStream(oss);
            return oss.str();
        })
        .def("__str__", [](const cmnObjectRegister & reg) {
            std::ostringstream oss;
            reg.ToStream(oss);
            return oss.str();
        });

    py::enum_<spdlog::level::level_enum>(m, "cmnLogLevel")
        .value("trace", spdlog::level::trace)
        .value("debug", spdlog::level::debug)
        .value("info", spdlog::level::info)
        .value("warn", spdlog::level::warn)
        .value("warning", spdlog::level::warn)
        .value("err", spdlog::level::err)
        .value("error", spdlog::level::err)
        .value("critical", spdlog::level::critical)
        .value("off", spdlog::level::off)
        .export_values();

    py::class_<cmnLog>(m, "cmnLog")
        .def_static("SetDefaultLogFileName", &cmnLog::SetDefaultLogFileName)
        .def_static("GetDefaultLogFileName", &cmnLog::GetDefaultLogFileName)
        .def_static("IsCreated", &cmnLog::IsCreated)
        .def_static("SetLevel", &cmnLog::SetLevel)
        .def_static("GetLevel", &cmnLog::GetLevel)
        .def_static("SetLoggerLevel", &cmnLog::SetLoggerLevel)
        .def_static("SetLoggerLevelMatching", &cmnLog::SetLoggerLevelMatching)
        .def_static("HaltDefaultLog", &cmnLog::HaltDefaultLog)
        .def_static("ResumeDefaultLog", &cmnLog::ResumeDefaultLog,
                    py::arg("level") = spdlog::level::trace)
        .def_static("SetDefaultLogFileLevel", &cmnLog::SetDefaultLogFileLevel,
                    py::arg("level") = spdlog::level::trace)
        .def_static("AddStdOut", [](spdlog::level::level_enum level) {
            cmnLog::AddStdOut(level);
        }, py::arg("level") = spdlog::level::warn)
        .def_static("AddStdErr", [](spdlog::level::level_enum level) {
            cmnLog::AddStdErr(level);
        }, py::arg("level") = spdlog::level::warn)
        .def_static("Flush", &cmnLog::Flush)
        .def_static("Shutdown", &cmnLog::Shutdown)
        .def_static("Log", [](spdlog::level::level_enum level, const std::string & message, const std::string & loggerName) {
            cmnLog::GetLogger(loggerName)->log(level, "{}", message);
        }, py::arg("level"), py::arg("message"), py::arg("logger") = "cisst");

    {
        py::class_<cmnSearchPath> pathCls(m, "cmnSearchPath");
        py::enum_<cmnSearchPath::Position>(pathCls, "Position")
            .value("HEAD", cmnSearchPath::Position::HEAD)
            .value("TAIL", cmnSearchPath::Position::TAIL)
            .export_values();
        pathCls
            .def(py::init<>())
            .def(py::init<const std::filesystem::path &>())
            .def("Set", py::overload_cast<const std::filesystem::path &>(&cmnSearchPath::Set))
            .def("Add", py::overload_cast<const std::filesystem::path &, cmnSearchPath::Position>(&cmnSearchPath::Add),
                 py::arg("path"), py::arg("position") = cmnSearchPath::Position::HEAD)
            .def("Find", py::overload_cast<const std::filesystem::path &>(&cmnSearchPath::Find, py::const_),
                 py::arg("filename"))
            .def("AddFromEnvironment", &cmnSearchPath::AddFromEnvironment,
                 py::arg("variableName"), py::arg("position") = cmnSearchPath::Position::HEAD)
            .def("Remove", py::overload_cast<const std::filesystem::path &>(&cmnSearchPath::Remove))
            .def("Has", py::overload_cast<const std::filesystem::path &>(&cmnSearchPath::Has, py::const_))
            .def_static("SharedLibrary", &cmnSearchPath::SharedLibrary)
            .def_static("Executable", &cmnSearchPath::Executable);
    }

    cdgBind_cisstCommon_cmnJointType(m);
}
