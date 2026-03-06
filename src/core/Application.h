#pragma once

#include "Renderer.h"
#include <SDL3/SDL.h>
#include <string>
#include <memory>

namespace Guardian {

class Application {
public:
    Application(const std::string& title, int width, int height);
    ~Application();

    void Run();
    void Quit();

    int GetWidth() const { return m_Width; }
    int GetHeight() const { return m_Height; }
    SDL_Window* GetWindow() const { return m_Window; }
    bool IsRunning() const { return m_Running; }

private:
    void ProcessEvents();
    void Update();
    void Render();

    SDL_Window* m_Window = nullptr;
    std::unique_ptr<Renderer> m_Renderer;
    
    int m_Width;
    int m_Height;
    bool m_Running = false;
    bool m_Minimized = false;
};

} // namespace Guardian
