#pragma once

#include <SDL3/SDL.h>

namespace Guardian {

class Texture {
public:
    explicit Texture(SDL_Texture* texture) : m_Texture(texture) {}
    ~Texture() {
        if (m_Texture) {
            SDL_DestroyTexture(m_Texture);
        }
    }

    SDL_Texture* GetSDLTexture() const { return m_Texture; }

    int GetWidth() const {
        float w, h;
        SDL_GetTextureSize(m_Texture, &w, &h);
        return static_cast<int>(w);
    }

    int GetHeight() const {
        float w, h;
        SDL_GetTextureSize(m_Texture, &w, &h);
        return static_cast<int>(h);
    }

private:
    SDL_Texture* m_Texture;
};

} // namespace Guardian
