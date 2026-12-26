#pragma once

#include "AUI/LogMessage.h"
#include <SDL3/SDL_stdinc.h>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <string>

/**
 * Logging macros.
 * Use these macros instead of calling the Log functions directly.
 */
#define AUI_LOG_INFO(...)                                                      \
    do {                                                                       \
        AUI::Log::info(__VA_ARGS__);                                           \
    } while (false)

#ifdef NDEBUG
#define AUI_LOG_DEBUG(...)                                                     \
    do {                                                                       \
    } while (false)

#define AUI_LOG_ERROR(...)                                                     \
    do {                                                                       \
        AUI::Log::error(__FILE__, __LINE__, __VA_ARGS__);                      \
    } while (false)
#else
#define AUI_LOG_DEBUG(...)                                                     \
    do {                                                                       \
        AUI::Log::info(__VA_ARGS__);                                           \
    } while (false)

#define AUI_LOG_ERROR(...)                                                     \
    do {                                                                       \
        AUI::Log::error(__FILE__, __LINE__, __VA_ARGS__);                      \
        std::abort();                                                          \
    } while (false)
#endif

#define AUI_LOG_WARN(...)                                                      \
    do {                                                                       \
        AUI::Log::warn(__VA_ARGS__);                                           \
    } while (false)

#define AUI_LOG_FATAL(...)                                                     \
    do {                                                                       \
        AUI::Log::error(__FILE__, __LINE__, __VA_ARGS__);                      \
        std::abort();                                                          \
    } while (false)

namespace AUI
{
/**
 * Facilitates logging info and errors to stdout and/or a log file, or to the
 * consumer's callback (see Core::setLogCallback()).
 *
 * Our logging system has 5 levels:
 *   AUI_LOG_INFO: Print the given string in release and debug.
 *   AUI_LOG_DEBUG: Print the given string in debug.
 *   AUI_LOG_WARN: Print "Warning: " followed by the given string in release
 *                 and debug. Never aborts.
 *   AUI_LOG_ERROR: Print file name, line number, and the given string. In
 *                  debug this will also std::abort().
 *   AUI_LOG_FATAL: Print file name, line number, and the given string. In
 *                  debug and release this will also std::abort().
 *
 * Use AUI_LOG_INFO for general info.
 * Use AUI_LOG_DEBUG for info that you don't want to show to players.
 * Use AUI_LOG_WARN for data errors (e.g. a save that fails to load).
 * Use AUI_LOG_ERROR for code errors that are recoverable in Release (make sure
 * you write appropriate recovery logic after the LOG_ERROR).
 * Use AUI_LOG_FATAL for code errors that are unrecoverable.
 */
class Log
{
public:
    /**
     * Prints the given info to stdout (and a file, if enableFileLogging() was
     * called.), then flushes the buffer.
     */
    static void info(const char* expression, ...) SDL_PRINTF_VARARG_FUNC(1);

    /**
     * Prints "Warning: " followed by the given info to stdout (and a file, if
     * enableFileLogging() was called.), then flushes the buffer.
     */
    static void warn(const char* expression, ...) SDL_PRINTF_VARARG_FUNC(1);

    /**
     * Prints the given info to stdout (and a file, if enableFileLogging() was
     * called.), then flushes the buffer.
     */
    static void error(const char* fileName, int line, const char* expression,
                      ...) SDL_PRINTF_VARARG_FUNC(3);

    /**
     * Opens a file with the given file name and enables file logging.
     *
     * Note: If a callback is set, the file won't be written to.
     */
    static void enableFileLogging(const std::string& fileName);

    /**
     * See Core::setLogCallback().
     */
    static void setCallback(LogCallback newCallback);

private:
    /** The file to write logs to, or nullptr if file logging isn't enabled. */
    static std::FILE* logFilePtr;

    /** If set, receives all messages instead of stdout and the log file. */
    static LogCallback callback;

    /**
     * Returns the text that results from formatting the given printf-style
     * expression.
     */
    static std::string format(const char* expression, std::va_list arg);

    /**
     * If a callback is set, passes the given message to it. Otherwise, writes
     * the message to stdout (and a file, if enabled).
     */
    static void write(const LogMessage& message);
};

} /* End namespace AUI */
