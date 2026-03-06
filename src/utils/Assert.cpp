#include "Assert.h"
#include "Logger.h"
#include <cstdlib>

namespace Guardian {

void Assert::IfFalse(bool condition, const std::string& msg) {
    if (!condition) Fail(msg);
}

void Assert::IfNull(void* ptr, const std::string& msg) {
    if (ptr == nullptr) Fail(msg);
}

void Assert::Fail(const std::string& msg) {
    Logger::Error("Assertion failed: " + msg);
    SDL_TriggerBreakpoint();
    std::abort();
}

} // namespace Guardian
