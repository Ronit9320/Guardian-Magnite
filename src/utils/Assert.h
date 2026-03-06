#pragma once

#include <SDL3/SDL.h>
#include <string>

namespace Guardian {

class Assert {
public:
    static void IfFalse(bool condition, const std::string& msg);
    static void IfNull(void* ptr, const std::string& msg);
    static void Fail(const std::string& msg);
};

} // namespace Guardian
