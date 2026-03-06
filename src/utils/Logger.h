#pragma once

#include <string>
#include <iostream>
#include <SDL3/SDL.h>

namespace Guardian {

enum class LogLevel {
    DEBUG,
    INFO,
    WARN,
    ERROR
};

class Logger {
public:
    static void SetLevel(LogLevel level) { s_Level = level; }
    
    static void Debug(const std::string& msg) { Log(LogLevel::DEBUG, msg); }
    static void Info(const std::string& msg) { Log(LogLevel::INFO, msg); }
    static void Warn(const std::string& msg) { Log(LogLevel::WARN, msg); }
    static void Error(const std::string& msg) { Log(LogLevel::ERROR, msg); }

    static void SDL(const std::string& context = "SDL") {
        Error(context + ": " + std::string(SDL_GetError()));
    }

    static LogLevel s_Level;

private:
    static void Log(LogLevel level, const std::string& msg);
};

} // namespace Guardian
