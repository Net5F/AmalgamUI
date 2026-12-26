#pragma once

#include <SDL3/SDL_stdinc.h>
#include <functional>
#include <string>

namespace AUI
{
/**
 * A message that was logged by this library.
 */
struct LogMessage {
    enum class Level : Uint8 {
        Info,
        Warning,
        /** Note: Some errors are fatal. If so, the library will std::abort()
                  after the message is logged. */
        Error
    };

    Level level{Level::Info};

    /** The message's text. Doesn't include a trailing newline. */
    std::string text{};

    /** If level == Error, the source file that the error occurred in.
        Otherwise, nullptr. */
    const char* fileName{nullptr};

    /** If level == Error, the line that the error occurred at. */
    int line{0};
};

/** See Core::setLogCallback(). */
using LogCallback = std::function<void(const LogMessage&)>;

} // namespace AUI
