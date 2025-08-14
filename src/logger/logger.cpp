#include "logger.h"

Logger g_Logger;

const char *LogLevelStr(LogLevel Level)
{
    switch (Level) {
        case LogLevel::Trace:
            return "Trace";
        case LogLevel::Debug:
            return "Debug";
        case LogLevel::Info:
            return "Info";
        case LogLevel::Warning:
            return "Warning";
        case LogLevel::Error:
            return "Error";
        case LogLevel::Critical:
            return "Critical";
    }
    return "Trace";
}
