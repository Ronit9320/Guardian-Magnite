#include "Logger.h"

namespace Guardian {

LogLevel Logger::s_Level = LogLevel::INFO;

void Logger::Log(LogLevel level, const std::string& msg) {
    if (level < s_Level) return;
    
    const char* prefix = "";
    switch (level) {
        case LogLevel::DEBUG: prefix = "[DEBUG]"; break;
        case LogLevel::INFO:  prefix = "[INFO]";  break;
        case LogLevel::WARN:  prefix = "[WARN]";  break;
        case LogLevel::ERROR: prefix = "[ERROR]"; break;
    }
    
    std::cout << prefix << " " << msg << std::endl;
}

} // namespace Guardian
