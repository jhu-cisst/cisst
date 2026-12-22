// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2026-12-21
//
// Copyright (c) 2026 Johns Hopkins University

/*!
  \file
  \brief spdlog-based logging configuration, shared sinks, and stream adapter for cisst.
  \ingroup cisstCommon
*/
#pragma once

#ifndef _cmnLog_h
#define _cmnLog_h

#include <cisstCommon/cmnPortability.h>

#include <spdlog/spdlog.h>
#include <spdlog/sinks/dist_sink.h>
#include <spdlog/fmt/fmt.h>

#if __has_include(<spdlog/fmt/std.h>)
#include <spdlog/fmt/std.h>
#else
#include <filesystem>
#include <string_view>
namespace fmt {
template <>
struct formatter<std::filesystem::path> : formatter<std::string_view> {
    template <typename FormatContext>
    auto format(const std::filesystem::path & p, FormatContext & ctx) const {
        const std::string s = p.string();
        return formatter<std::string_view>::format(s, ctx);
    }
};
}
#endif

#include <memory>
#include <ostream>
#include <streambuf>
#include <string>

// Always include last
#include <cisstCommon/cmnExport.h>

/*!
  \brief Central manager for cisst's spdlog sinks and named loggers.
  \ingroup cisstCommon

  All cisst loggers share a single thread-safe distribution sink
  (`spdlog::sinks::dist_sink_mt`) managed by `cmnLog`. By default, `cmnLog`
  attaches a file sink writing to `"cisstLog.txt"` (unless disabled with
  `SetDefaultLogFileName("")` or `HaltDefaultLog()`). Additional sinks—such as
  colorized `stderr`/`stdout`, `std::ostream` capture streams, Qt GUI sinks, or
  ROS sinks—can be attached or removed at any time and take effect immediately
  across all loggers.
*/
class CISST_EXPORT cmnLog
{
public:
    /*! Set the filename of the default log file before `cmnLog` is initialized.
      Pass an empty string `""` to disable creating a default log file on disk.
      \return `true` if `cmnLog` was not yet created and the name was updated. */
    static bool SetDefaultLogFileName(const std::string & defaultLogFileName);

    /*! Return the configured default log file name. */
    static std::string GetDefaultLogFileName(void);

    /*! Return `true` once the `cmnLog` singleton has been initialized. */
    static bool IsCreated(void);

    /*! Return the default `"cisst"` logger (also installed as `spdlog::default_logger()`). */
    static const std::shared_ptr<spdlog::logger> & Logger(void);

    /*! Retrieve an existing named logger, or create and register one attached
      to `cmnLog`'s shared distribution sink with the current default level. */
    static std::shared_ptr<spdlog::logger> GetLogger(const std::string & name);

    /*! Set the default log level for newly created loggers and update all
      currently registered loggers. */
    static void SetLevel(spdlog::level::level_enum level);

    /*! Get the default log level applied to newly created loggers. */
    static spdlog::level::level_enum GetLevel(void);

    /*! Set the log level for a specific named logger (creating it if needed,
      so levels can be pre-configured before components are instantiated). */
    static void SetLoggerLevel(const std::string & name,
                               spdlog::level::level_enum level);

    /*! Set the log level for all currently registered loggers whose name
      contains `pattern`. */
    static size_t SetLoggerLevelMatching(const std::string & pattern,
                                         spdlog::level::level_enum level);

    /*! Detach the default log file sink (`cisstLog.txt`) without deleting the file. */
    static void HaltDefaultLog(void);

    /*! Re-attach (or create) the default log file sink with the given sink level. */
    static void ResumeDefaultLog(spdlog::level::level_enum level = spdlog::level::trace);

    /*! Set the sink filter level on the default log file sink. */
    static void SetDefaultLogFileLevel(spdlog::level::level_enum level = spdlog::level::trace);

    /*! Add a colorized `stdout` console sink (idempotent: updates level if already added). */
    static spdlog::sink_ptr AddStdOut(spdlog::level::level_enum level = spdlog::level::warn);

    /*! Add a colorized `stderr` console sink (idempotent: updates level if already added). */
    static spdlog::sink_ptr AddStdErr(spdlog::level::level_enum level = spdlog::level::warn);

    /*! Attach an arbitrary `std::ostream` as a sink (useful for tests or stream capture). */
    static spdlog::sink_ptr AddStream(std::ostream & outputStream,
                                      spdlog::level::level_enum level = spdlog::level::trace);

    /*! Detach a previously added `std::ostream` sink. */
    static void RemoveStream(std::ostream & outputStream);

    /*! Attach a custom `spdlog::sinks::sink` to the shared distribution sink. */
    static void AddSink(const spdlog::sink_ptr & sink);

    /*! Detach a custom `spdlog::sinks::sink` from the shared distribution sink. */
    static void RemoveSink(const spdlog::sink_ptr & sink);

    /*! Return the shared thread-safe distribution sink. */
    static std::shared_ptr<spdlog::sinks::dist_sink_mt> GetDistSink(void);

    /*! Flush all sinks. */
    static void Flush(void);

    /*! Flush and remove all sinks and silence logging (useful before exit). */
    static void Shutdown(void);
};


/*!
  \brief Line-buffering `std::streambuf` adapter forwarding `std::ostream` output to a `spdlog::logger`.
  \ingroup cisstCommon

  Useful when passing an `std::ostream` to external libraries (e.g. `Amp1394`)
  so each line written to the stream is logged atomically through `spdlog`.
*/
class CISST_EXPORT cmnLogStreambuf : public std::streambuf
{
public:
    explicit cmnLogStreambuf(std::shared_ptr<spdlog::logger> logger,
                             spdlog::level::level_enum level = spdlog::level::info);
    ~cmnLogStreambuf() override;

    void SetLogger(std::shared_ptr<spdlog::logger> logger);
    void SetLevel(spdlog::level::level_enum level);

protected:
    int_type overflow(int_type ch) override;
    std::streamsize xsputn(const char * s, std::streamsize count) override;
    int sync(void) override;

private:
    void FlushLine(std::string & buffer);
    std::string & ThreadBuffer(void);

    std::shared_ptr<spdlog::logger> m_logger;
    spdlog::level::level_enum m_level;
};

#endif // _cmnLog_h
