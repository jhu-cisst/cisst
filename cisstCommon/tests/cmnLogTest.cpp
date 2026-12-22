// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2026-12-21
//
// Copyright (c) 2026 Johns Hopkins University

#include "cmnLogTest.h"

#include <cisstCommon/cmnDataFunctionsEigen.h>
#include <cisstCommon/cmnLog.h>
#include <cisstCommon/cmnSearchPath.h>

#include <sstream>

void cmnLogTest::TestDefaultFileName(void)
{
    if (!cmnLog::IsCreated()) {
        CPPUNIT_ASSERT_EQUAL(std::string("cisstLog.txt"), cmnLog::GetDefaultLogFileName());
        CPPUNIT_ASSERT_EQUAL(true, cmnLog::SetDefaultLogFileName("testLog.txt"));
        CPPUNIT_ASSERT_EQUAL(std::string("testLog.txt"), cmnLog::GetDefaultLogFileName());
        cmnLog::Logger();
        CPPUNIT_ASSERT_EQUAL(true, cmnLog::IsCreated());
    }
    CPPUNIT_ASSERT_EQUAL(false, cmnLog::SetDefaultLogFileName("otherLog.txt"));
}


void cmnLogTest::TestStreamCaptureAndLevels(void)
{
    const auto savedLevel = cmnLog::GetLevel();
    std::ostringstream captured;
    cmnLog::AddStream(captured, spdlog::level::trace);

    auto logger = cmnLog::GetLogger("cmnLogTestComponent");
    logger->set_level(spdlog::level::warn);
    logger->info("hidden-info");
    logger->warn("visible-warn");

    CPPUNIT_ASSERT(captured.str().find("hidden-info") == std::string::npos);
    CPPUNIT_ASSERT(captured.str().find("visible-warn") != std::string::npos);
    CPPUNIT_ASSERT(captured.str().find("[cmnLogTestComponent]") != std::string::npos);

    captured.str("");
    cmnLog::SetLoggerLevelMatching("cmnLogTest", spdlog::level::debug);
    logger->debug("now-visible-debug");
    CPPUNIT_ASSERT(captured.str().find("now-visible-debug") != std::string::npos);

    cmnLog::RemoveStream(captured);
    cmnLog::SetLevel(savedLevel);
}


void cmnLogTest::TestLogStreambuf(void)
{
    const auto savedLevel = cmnLog::GetLevel();
    std::ostringstream captured;
    cmnLog::AddStream(captured, spdlog::level::trace);

    auto logger = cmnLog::GetLogger("cmnStreambufLogger");
    logger->set_level(spdlog::level::info);

    {
        cmnLogStreambuf buf(logger, spdlog::level::info);
        std::ostream stream(&buf);
        stream << "board 0: status ok\n";
        stream << "board 1: partial";
    }

    CPPUNIT_ASSERT(captured.str().find("board 0: status ok") != std::string::npos);
    CPPUNIT_ASSERT(captured.str().find("board 1: partial") != std::string::npos);

    cmnLog::RemoveStream(captured);
    cmnLog::SetLevel(savedLevel);
}


void cmnLogTest::TestFormatters(void)
{
    Eigen::Vector3d v(1.5, -2.0, 3.25);
    const std::string formattedVec = fmt::format("{}", v);
    CPPUNIT_ASSERT(formattedVec.find("1.5") != std::string::npos);
    CPPUNIT_ASSERT(formattedVec.find("-2") != std::string::npos);
    CPPUNIT_ASSERT(formattedVec.find("3.25") != std::string::npos);

    cmnSearchPath path;
    path.Set(std::string("/tmp/cisst_test_dir"));
    const std::string formattedObj = fmt::format("{}", path);
    CPPUNIT_ASSERT(formattedObj.find("cisst_test_dir") != std::string::npos);
}
