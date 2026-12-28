// log.hpp — tiny leveled logger (stderr), configurable via LING_LOG_LEVEL.
#pragma once
#include <cstdio>
#include <string>

namespace ling {

enum class LogLevel : int { Trace = 0, Debug = 1, Info = 2, Warn = 3, Error = 4, Off = 5 };

LogLevel log_level();
void     set_log_level(LogLevel l);
void     log_write(LogLevel l, const std::string& msg);

// printf-style helpers. Kept as free functions so call sites read cleanly.
void log_line(LogLevel l, const char* fmt, ...) __attribute__((format(printf, 2, 3)));

#define LING_TRACE(...) ::ling::log_line(::ling::LogLevel::Trace, __VA_ARGS__)
#define LING_DEBUG(...) ::ling::log_line(::ling::LogLevel::Debug, __VA_ARGS__)
#define LING_INFO(...)  ::ling::log_line(::ling::LogLevel::Info,  __VA_ARGS__)
#define LING_WARN(...)  ::ling::log_line(::ling::LogLevel::Warn,  __VA_ARGS__)
#define LING_ERROR(...) ::ling::log_line(::ling::LogLevel::Error, __VA_ARGS__)

}  // namespace ling
