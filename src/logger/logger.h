#pragma once

#include <format>
#include <fstream>
#include <utility/utils.h>

enum class LogLevel
{
    Trace = 0,
    Debug,
    Info,
    Warning,
    Error,
    Critical,
};

const char *LogLevelStr(LogLevel Level);

class Logger
{
    LogLevel m_Level = LogLevel::Info;
    std::ofstream m_Logfile;

public:
    void SetLogLevel(LogLevel Level)
    {
        m_Level = Level;
    }

    template<typename... TArgs>
    void Log(LogLevel Level, std::format_string<TArgs...> Fmt, TArgs&&... Args)
    {
        if(Level < m_Level)
            return;
        if (m_Logfile.is_open()) {
            m_Logfile << std::format("[{}] {}: {}", Utility::current_date_time(), LogLevelStr(Level), std::format(Fmt, std::forward<TArgs>(Args)...)) << "\n" << std::flush;
        }
    }

    template<typename... TArgs>
    void Log(std::format_string<TArgs...> Fmt, TArgs&&... Args)
    {
        Log(LogLevel::Info, Fmt, std::forward<TArgs>(Args)...);
    }

    Logger() {
        m_Logfile = std::ofstream("C:\\Temp\\dl1_mod_log.txt", std::ios::app);
    }
};

extern Logger g_Logger;
