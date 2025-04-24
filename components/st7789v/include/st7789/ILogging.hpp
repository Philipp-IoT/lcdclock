/**
 * @file
 * @date 2025-04-24
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Simple interface for logging. Abstracts platform specific logging implementations.
 */

#pragma once

#include <cstdint>
#include <functional>
#include <optional>
#include <span>

namespace St7789v
{

    /// Interface for outputting log messages
    class ILogging
    {
    public:
        virtual ~ILogging() = default;

        /// Enumeration for the log levels
        enum class Level
        {
            Debug,
            Info,
            Warning,
            Error,
            Critical
        };

        /**
         * @brief Output a log message
         * 
         * @param level The log level of the message
         * @param tag The tag of the message
         * @param format The format of the message
         * @param ... Varargs to be replaced into the log
         */
        virtual void Log(Level level, const char* tag, const char* format, ...) const = 0;
    };

}  // namespace St7798v
