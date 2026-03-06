#pragma once

#include <chrono>

namespace Guardian {

class Timer {
public:
    Timer() { Start(); }
    
    void Start() { 
        m_Start = std::chrono::high_resolution_clock::now(); 
    }
    
    float Elapsed() const {
        auto now = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<float>(now - m_Start).count();
    }
    
    float Delta() {
        float dt = Elapsed();
        Start();
        return dt;
    }

private:
    std::chrono::high_resolution_clock::time_point m_Start;
};

} // namespace Guardian
