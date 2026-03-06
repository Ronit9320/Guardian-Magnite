#include "Input.h"
#include <cmath>

namespace Guardian {

std::vector<SDL_Scancode> Input::s_KeysPressedThisFrame;
std::vector<SDL_Scancode> Input::s_KeysReleasedThisFrame;
std::unordered_map<SDL_Scancode, bool> Input::s_KeyStates;
std::unordered_map<int, bool> Input::s_MouseButtonStates;
std::vector<int> Input::s_MouseButtonsPressedThisFrame;

float Input::s_MouseX = 0;
float Input::s_MouseY = 0;
float Input::s_MouseDeltaX = 0;
float Input::s_MouseDeltaY = 0;
float Input::s_MouseWheelX = 0;
float Input::s_MouseWheelY = 0;

void Input::BeginFrame() {
    s_KeysPressedThisFrame.clear();
    s_KeysReleasedThisFrame.clear();
    s_MouseButtonsPressedThisFrame.clear();
    s_MouseDeltaX = 0;
    s_MouseDeltaY = 0;
    s_MouseWheelX = 0;
    s_MouseWheelY = 0;
}

void Input::ProcessEvent(const SDL_Event& event) {
    switch (event.type) {
        case SDL_EVENT_KEY_DOWN: {
            SDL_Scancode scancode = event.key.scancode;
            if (!s_KeyStates[scancode]) {
                s_KeysPressedThisFrame.push_back(scancode);
            }
            s_KeyStates[scancode] = true;
            break;
        }
        case SDL_EVENT_KEY_UP: {
            SDL_Scancode scancode = event.key.scancode;
            s_KeyStates[scancode] = false;
            s_KeysReleasedThisFrame.push_back(scancode);
            break;
        }
        case SDL_EVENT_MOUSE_MOTION: {
            float newX = static_cast<float>(event.motion.x);
            float newY = static_cast<float>(event.motion.y);
            s_MouseDeltaX = newX - s_MouseX;
            s_MouseDeltaY = newY - s_MouseY;
            s_MouseX = newX;
            s_MouseY = newY;
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            int button = event.button.button;
            if (!s_MouseButtonStates[button]) {
                s_MouseButtonsPressedThisFrame.push_back(button);
            }
            s_MouseButtonStates[button] = true;
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            s_MouseButtonStates[event.button.button] = false;
            break;
        }
        case SDL_EVENT_MOUSE_WHEEL: {
            s_MouseWheelX += event.wheel.x;
            s_MouseWheelY += event.wheel.y;
            break;
        }
    }
}

bool Input::IsKeyDown(SDL_Scancode key) {
    return s_KeyStates[key];
}

bool Input::IsKeyPressed(SDL_Scancode key) {
    for (auto scancode : s_KeysPressedThisFrame) {
        if (scancode == key) return true;
    }
    return false;
}

bool Input::IsKeyReleased(SDL_Scancode key) {
    for (auto scancode : s_KeysReleasedThisFrame) {
        if (scancode == key) return true;
    }
    return false;
}

bool Input::IsMouseButtonDown(int button) {
    return s_MouseButtonStates[button];
}

bool Input::IsMouseButtonPressed(int button) {
    for (auto b : s_MouseButtonsPressedThisFrame) {
        if (b == button) return true;
    }
    return false;
}

float Input::GetMouseX() { return s_MouseX; }
float Input::GetMouseY() { return s_MouseY; }
float Input::GetMouseDeltaX() { return s_MouseDeltaX; }
float Input::GetMouseDeltaY() { return s_MouseDeltaY; }
float Input::GetMouseWheelX() { return s_MouseWheelX; }
float Input::GetMouseWheelY() { return s_MouseWheelY; }

} // namespace Guardian
