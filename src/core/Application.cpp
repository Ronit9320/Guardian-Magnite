#include "Application.h"
#include "Renderer.h"
#include "Input.h"
#include <SDL3/SDL.h>
#include <iostream>

namespace Guardian {

Application::Application(const std::string& title, int width, int height)
    : m_Width(width), m_Height(height) 
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
        return;
    }

    m_Window = SDL_CreateWindow(
        title.c_str(),
        width, height,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY
    );

    if (!m_Window) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
        return;
    }

    m_Renderer = std::make_unique<Renderer>(m_Window);
    m_Running = true;
}

Application::~Application() {
    m_Renderer.reset();
    if (m_Window) {
        SDL_DestroyWindow(m_Window);
    }
    SDL_Quit();
}

void Application::Run() {
    while (m_Running) {
        ProcessEvents();
        Update();
        Render();
    }
}

void Application::Quit() {
    m_Running = false;
}

void Application::ProcessEvents() {
    Input::BeginFrame();
    
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                Quit();
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                m_Width = event.window.data1;
                m_Height = event.window.data2;
                break;
            case SDL_EVENT_WINDOW_MINIMIZED:
                m_Minimized = true;
                break;
            case SDL_EVENT_WINDOW_RESTORED:
                m_Minimized = false;
                break;
        }
        Input::ProcessEvent(event);
    }
}

void Application::Update() {
    if (m_Minimized) return;
}

void Application::Render() {
    if (m_Minimized) return;
    
    m_Renderer->BeginFrame();
    m_Renderer->EndFrame();
}

} // namespace Guardian
