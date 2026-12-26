#include "AUI/Internal/Log.h"
#include <array>
#include <cstdio>
#include <cstdarg>
#include <utility>

namespace AUI
{
std::FILE* Log::logFilePtr{nullptr};
LogCallback Log::callback{};

void Log::info(const char* expression, ...)
{
    std::va_list arg;
    va_start(arg, expression);
    write({LogMessage::Level::Info, format(expression, arg)});
    va_end(arg);
}

void Log::warn(const char* expression, ...)
{
    std::va_list arg;
    va_start(arg, expression);
    write({LogMessage::Level::Warning, format(expression, arg)});
    va_end(arg);
}

void Log::error(const char* fileName, int line, const char* expression, ...)
{
    std::va_list arg;
    va_start(arg, expression);
    write({LogMessage::Level::Error, format(expression, arg), fileName, line});
    va_end(arg);
}

void Log::enableFileLogging(const std::string& fileName)
{
    // Open the log file.
    logFilePtr = fopen(fileName.c_str(), "w");
    if (logFilePtr == nullptr) {
        std::printf("Failed to open log file for writing.\n");
    }
}

void Log::setCallback(LogCallback newCallback)
{
    callback = std::move(newCallback);
}

std::string Log::format(const char* expression, std::va_list arg)
{
    // Copy the va_list in case we need to format twice, since it's undefined
    // to use it twice.
    std::va_list argCopy;
    va_copy(argCopy, arg);

    // Try to format into a stack buffer that's large enough for most messages.
    std::string text{};
    std::array<char, 1024> buffer{};
    int length{std::vsnprintf(buffer.data(), buffer.size(), expression, arg)};
    if (length < 0) {
        // Failed to format. The raw expression is better than nothing.
        text = expression;
    }
    else if (static_cast<std::size_t>(length) < buffer.size()) {
        text.assign(buffer.data(), length);
    }
    else {
        // The text didn't fit. Format it directly into the string.
        // Note: vsnprintf's size includes the null terminator, which lands on
        //       the string's own terminator.
        text.resize(length);
        std::vsnprintf(text.data(), text.size() + 1, expression, argCopy);
    }

    va_end(argCopy);
    return text;
}

void Log::write(const LogMessage& message)
{
    // If the consumer is handling our messages, pass this one to them.
    if (callback) {
        callback(message);
        return;
    }

    std::string output{};
    if (message.level == LogMessage::Level::Warning) {
        output += "Warning: ";
    }
    else if (message.level == LogMessage::Level::Error) {
        output += "Error at file: ";
        output += message.fileName;
        output += ", line: " + std::to_string(message.line) + "\n";
    }
    output += message.text + "\n";

    // If enabled, write to file.
    if (logFilePtr != nullptr) {
        std::fwrite(output.data(), 1, output.size(), logFilePtr);
        std::fflush(logFilePtr);
    }

    // Write to stdout.
    std::fwrite(output.data(), 1, output.size(), stdout);
    std::fflush(stdout);
}

} // namespace AUI
