#pragma once

#include <SDL3/SDL.h>
#include <unordered_map>
#include <vector>

namespace Guardian {

class Input {
public:
    static void BeginFrame();
    static void ProcessEvent(const SDL_Event& event);
    
    static bool IsKeyDown(SDL_Scancode key);
    static bool IsKeyPressed(SDL_Scancode key);
    static bool IsKeyReleased(SDL_Scancode key);
    
    static bool IsMouseButtonDown(int button);
    static bool IsMouseButtonPressed(int button);
    
    static float GetMouseX();
    static float GetMouseY();
    static float GetMouseDeltaX();
    static float GetMouseDeltaY();
    static float GetMouseWheelX();
    static float GetMouseWheelY();

private:
    static std::vector<SDL_Scancode> s_KeysPressedThisFrame;
    static std::vector<SDL_Scancode> s_KeysReleasedThisFrame;
    static std::unordered_map<SDL_Scancode, bool> s_KeyStates;
    static std::unordered_map<int, bool> s_MouseButtonStates;
    static std::vector<int> s_MouseButtonsPressedThisFrame;
    
    static float s_MouseX;
    static float s_MouseY;
    static float s_MouseDeltaX;
    static float s_MouseDeltaY;
    static float s_MouseWheelX;
    static float s_MouseWheelY;
};

} // namespace Guardian
