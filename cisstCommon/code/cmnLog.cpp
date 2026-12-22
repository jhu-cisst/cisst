// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2026-12-21
//
// Copyright (c) 2026 Johns Hopkins University

#include <cisstCommon/cmnLog.h>
#include <cisstRevision.h>
#include <cisstCommon/cmnSearchPath.h>
#include <cisstCommon/cmnUnits.h>

#include <spdlog/pattern_formatter.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/ostream_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <atomic>
#include <cstring>
#include <map>
#include <mutex>
#include <unordered_map>

namespace {

constexpr const char * kCisstLogPattern = "[%Y-%m-%d %H:%M:%S.%e] [%n] [%^%l%$] %v";

struct cmnLogState {
    std::mutex Mutex;
    std::shared_ptr<spdlog::sinks::dist_sink_mt> DistSink;
    std::shared_ptr<spdlog::sinks::basic_file_sink_mt> DefaultFileSink;
    spdlog::sink_ptr StdOutSink;
    spdlog::sink_ptr StdErrSink;
    std::map<std::ostream *, spdlog::sink_ptr> StreamSinks;
    std::shared_ptr<spdlog::logger> DefaultLogger;
    spdlog::level::level_enum DefaultLevel = spdlog::level::info;
    bool DefaultFileAttached = false;
};

std::atomic<bool> g_cmnLogCreated{false};
std::mutex g_cmnLogFileNameMutex;
std::string g_defaultLogFileName = "cisstLog.txt";

void ConfigureSinkPattern(const spdlog::sink_ptr & sink)
{
    sink->set_pattern(kCisstLogPattern);
}

std::shared_ptr<spdlog::logger> CreateLoggerLocked(cmnLogState & state, const std::string & name)
{
    const std::string effectiveName = name.empty() ? "cisst" : name;
    auto existing = spdlog::get(effectiveName);
    if (existing) {
        return existing;
    }
    auto logger = std::make_shared<spdlog::logger>(effectiveName, state.DistSink);
    logger->set_level(state.DefaultLevel);
    logger->flush_on(spdlog::level::err);
    spdlog::register_logger(logger);
    return logger;
}

cmnLogState & GetState(void)
{
    static cmnLogState state;
    static std::once_flag initFlag;
    std::call_once(initFlag, []() {
        std::string fileName;
        {
            std::lock_guard<std::mutex> nameLock(g_cmnLogFileNameMutex);
            fileName = g_defaultLogFileName;
        }

        state.DistSink = std::make_shared<spdlog::sinks::dist_sink_mt>();
        state.DistSink->set_level(spdlog::level::trace);

        if (!fileName.empty()) {
            try {
                state.DefaultFileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(fileName, true);
                state.DefaultFileSink->set_level(spdlog::level::trace);
                ConfigureSinkPattern(state.DefaultFileSink);
                state.DistSink->add_sink(state.DefaultFileSink);
                state.DefaultFileAttached = true;
            } catch (const spdlog::spdlog_ex &) {
                // Directory may be read-only; proceed without default file sink
                state.DefaultFileSink.reset();
                state.DefaultFileAttached = false;
            }
        }

        state.DefaultLogger = CreateLoggerLocked(state, "cisst");
        spdlog::set_default_logger(state.DefaultLogger);
        g_cmnLogCreated.store(true, std::memory_order_release);

        if (state.DefaultFileAttached) {
            state.DefaultLogger->info("{}", CISST_FULL_REVISION);
            std::filesystem::path result = "undefined";
            cmnSearchPath::GetCisstRoot(result);
            state.DefaultLogger->info("CISST_ROOT: {}", result);
            result = "undefined";
            cmnSearchPath::GetCisstShare(result);
            state.DefaultLogger->info("cisst share: {}", result);
            state.DefaultLogger->info("cmn_m: {}, cmn_kg: {}", cmn_m, cmn_kg);
        }
    });
    return state;
}

} // anonymous namespace


bool cmnLog::SetDefaultLogFileName(const std::string & defaultLogFileName)
{
    if (IsCreated()) {
        return false;
    }
    std::lock_guard<std::mutex> lock(g_cmnLogFileNameMutex);
    if (IsCreated()) {
        return false;
    }
    g_defaultLogFileName = defaultLogFileName;
    return true;
}


std::string cmnLog::GetDefaultLogFileName(void)
{
    std::lock_guard<std::mutex> lock(g_cmnLogFileNameMutex);
    return g_defaultLogFileName;
}


bool cmnLog::IsCreated(void)
{
    return g_cmnLogCreated.load(std::memory_order_acquire);
}


const std::shared_ptr<spdlog::logger> & cmnLog::Logger(void)
{
    return GetState().DefaultLogger;
}


std::shared_ptr<spdlog::logger> cmnLog::GetLogger(const std::string & name)
{
    auto & state = GetState();
    const std::string effectiveName = name.empty() ? "cisst" : name;
    if (auto existing = spdlog::get(effectiveName)) {
        return existing;
    }
    std::lock_guard<std::mutex> lock(state.Mutex);
    return CreateLoggerLocked(state, effectiveName);
}


void cmnLog::SetLevel(spdlog::level::level_enum level)
{
    auto & state = GetState();
    {
        std::lock_guard<std::mutex> lock(state.Mutex);
        state.DefaultLevel = level;
    }
    spdlog::set_level(level);
}


spdlog::level::level_enum cmnLog::GetLevel(void)
{
    auto & state = GetState();
    std::lock_guard<std::mutex> lock(state.Mutex);
    return state.DefaultLevel;
}


void cmnLog::SetLoggerLevel(const std::string & name,
                            spdlog::level::level_enum level)
{
    auto logger = GetLogger(name);
    if (logger) {
        logger->set_level(level);
    }
}


size_t cmnLog::SetLoggerLevelMatching(const std::string & pattern,
                                      spdlog::level::level_enum level)
{
    GetState();
    size_t count = 0;
    spdlog::apply_all([&](std::shared_ptr<spdlog::logger> l) {
        if (l && (l->name().find(pattern) != std::string::npos)) {
            l->set_level(level);
            ++count;
        }
    });
    return count;
}


void cmnLog::HaltDefaultLog(void)
{
    auto & state = GetState();
    std::lock_guard<std::mutex> lock(state.Mutex);
    if (state.DefaultFileSink && state.DefaultFileAttached) {
        state.DistSink->remove_sink(state.DefaultFileSink);
        state.DefaultFileAttached = false;
    }
}


void cmnLog::ResumeDefaultLog(spdlog::level::level_enum level)
{
    auto & state = GetState();
    std::lock_guard<std::mutex> lock(state.Mutex);
    if (!state.DefaultFileSink) {
        const std::string fileName = GetDefaultLogFileName();
        if (fileName.empty()) {
            return;
        }
        try {
            state.DefaultFileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(fileName, false);
            ConfigureSinkPattern(state.DefaultFileSink);
        } catch (const spdlog::spdlog_ex &) {
            return;
        }
    }
    state.DefaultFileSink->set_level(level);
    if (!state.DefaultFileAttached) {
        state.DistSink->add_sink(state.DefaultFileSink);
        state.DefaultFileAttached = true;
    }
}


void cmnLog::SetDefaultLogFileLevel(spdlog::level::level_enum level)
{
    auto & state = GetState();
    std::lock_guard<std::mutex> lock(state.Mutex);
    if (state.DefaultFileSink) {
        state.DefaultFileSink->set_level(level);
    }
}


spdlog::sink_ptr cmnLog::AddStdOut(spdlog::level::level_enum level)
{
    auto & state = GetState();
    std::lock_guard<std::mutex> lock(state.Mutex);
    if (!state.StdOutSink) {
        state.StdOutSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        ConfigureSinkPattern(state.StdOutSink);
        state.DistSink->add_sink(state.StdOutSink);
    }
    state.StdOutSink->set_level(level);
    return state.StdOutSink;
}


spdlog::sink_ptr cmnLog::AddStdErr(spdlog::level::level_enum level)
{
    auto & state = GetState();
    std::lock_guard<std::mutex> lock(state.Mutex);
    if (!state.StdErrSink) {
        state.StdErrSink = std::make_shared<spdlog::sinks::stderr_color_sink_mt>();
        ConfigureSinkPattern(state.StdErrSink);
        state.DistSink->add_sink(state.StdErrSink);
    }
    state.StdErrSink->set_level(level);
    return state.StdErrSink;
}


spdlog::sink_ptr cmnLog::AddStream(std::ostream & outputStream,
                                   spdlog::level::level_enum level)
{
    auto & state = GetState();
    std::lock_guard<std::mutex> lock(state.Mutex);
    auto it = state.StreamSinks.find(&outputStream);
    if (it == state.StreamSinks.end()) {
        auto sink = std::make_shared<spdlog::sinks::ostream_sink_mt>(outputStream, true);
        ConfigureSinkPattern(sink);
        sink->set_level(level);
        state.DistSink->add_sink(sink);
        state.StreamSinks[&outputStream] = sink;
        return sink;
    }
    it->second->set_level(level);
    return it->second;
}


void cmnLog::RemoveStream(std::ostream & outputStream)
{
    auto & state = GetState();
    std::lock_guard<std::mutex> lock(state.Mutex);
    auto it = state.StreamSinks.find(&outputStream);
    if (it != state.StreamSinks.end()) {
        state.DistSink->remove_sink(it->second);
        state.StreamSinks.erase(it);
    }
}


void cmnLog::AddSink(const spdlog::sink_ptr & sink)
{
    if (!sink) {
        return;
    }
    auto & state = GetState();
    std::lock_guard<std::mutex> lock(state.Mutex);
    state.DistSink->add_sink(sink);
}


void cmnLog::RemoveSink(const spdlog::sink_ptr & sink)
{
    if (!sink) {
        return;
    }
    auto & state = GetState();
    std::lock_guard<std::mutex> lock(state.Mutex);
    state.DistSink->remove_sink(sink);
}


std::shared_ptr<spdlog::sinks::dist_sink_mt> cmnLog::GetDistSink(void)
{
    return GetState().DistSink;
}


void cmnLog::Flush(void)
{
    if (!IsCreated()) {
        return;
    }
    GetState().DistSink->flush();
}


void cmnLog::Shutdown(void)
{
    if (!IsCreated()) {
        return;
    }
    auto & state = GetState();
    state.DistSink->flush();
    {
        std::lock_guard<std::mutex> lock(state.Mutex);
        state.DistSink->set_sinks({});
        state.DefaultFileAttached = false;
        state.StdOutSink.reset();
        state.StdErrSink.reset();
        state.StreamSinks.clear();
        state.DefaultLevel = spdlog::level::off;
    }
    spdlog::set_level(spdlog::level::off);
}


// ---------------------------------------------------------------------------
// cmnLogStreambuf
// ---------------------------------------------------------------------------

cmnLogStreambuf::cmnLogStreambuf(std::shared_ptr<spdlog::logger> logger,
                                 spdlog::level::level_enum level):
    m_logger(std::move(logger)),
    m_level(level)
{
}


namespace {
std::unordered_map<const cmnLogStreambuf *, std::string> & ThreadBufferMap(void)
{
    thread_local std::unordered_map<const cmnLogStreambuf *, std::string> buffers;
    return buffers;
}
}

cmnLogStreambuf::~cmnLogStreambuf()
{
    auto & buffers = ThreadBufferMap();
    auto it = buffers.find(this);
    if (it != buffers.end()) {
        if (!it->second.empty()) {
            FlushLine(it->second);
        }
        buffers.erase(it);
    }
}


void cmnLogStreambuf::SetLogger(std::shared_ptr<spdlog::logger> logger)
{
    m_logger = std::move(logger);
}


void cmnLogStreambuf::SetLevel(spdlog::level::level_enum level)
{
    m_level = level;
}


std::string & cmnLogStreambuf::ThreadBuffer(void)
{
    return ThreadBufferMap()[this];
}


void cmnLogStreambuf::FlushLine(std::string & buffer)
{
    if (!buffer.empty() && buffer.back() == '\r') {
        buffer.pop_back();
    }
    auto logger = m_logger ? m_logger : cmnLog::Logger();
    if (logger) {
        logger->log(m_level, "{}", buffer);
    }
    buffer.clear();
}


cmnLogStreambuf::int_type cmnLogStreambuf::overflow(int_type ch)
{
    if (traits_type::eq_int_type(ch, traits_type::eof())) {
        return traits_type::not_eof(ch);
    }
    const char c = traits_type::to_char_type(ch);
    std::string & buf = ThreadBuffer();
    if (c == '\n') {
        FlushLine(buf);
    } else {
        buf += c;
    }
    return ch;
}


std::streamsize cmnLogStreambuf::xsputn(const char * s, std::streamsize count)
{
    std::string & buf = ThreadBuffer();
    const char * start = s;
    const char * end = s + count;
    while (start < end) {
        const char * nl = static_cast<const char *>(std::memchr(start, '\n', static_cast<size_t>(end - start)));
        if (nl) {
            buf.append(start, static_cast<size_t>(nl - start));
            FlushLine(buf);
            start = nl + 1;
        } else {
            buf.append(start, static_cast<size_t>(end - start));
            break;
        }
    }
    return count;
}


int cmnLogStreambuf::sync(void)
{
    std::string & buf = ThreadBuffer();
    if (!buf.empty()) {
        FlushLine(buf);
    }
    return 0;
}
