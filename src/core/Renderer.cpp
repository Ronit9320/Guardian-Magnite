#include "Renderer.h"
#include "Texture.h"
#include <SDL3/SDL.h>
#include <iostream>

namespace Guardian {

Renderer::Renderer(SDL_Window* window) {
    SDL_PropertiesID props = SDL_CreateProperties();
    SDL_SetPointerProperty(props, SDL_PROP_RENDERER_CREATE_WINDOW_POINTER, window);
    SDL_SetNumberProperty(props, SDL_PROP_RENDERER_CREATE_PRESENT_VSYNC_NUMBER, 1);
    m_Renderer = SDL_CreateRendererWithProperties(props);
    SDL_DestroyProperties(props);
    
    if (!m_Renderer) {
        std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << std::endl;
    }
}

Renderer::~Renderer() {
    if (m_Renderer) {
        SDL_DestroyRenderer(m_Renderer);
    }
}

void Renderer::BeginFrame() {
    SetDrawColor(0, 0, 0, 255);
    Clear();
}

void Renderer::EndFrame() {
    Present();
}

void Renderer::SetDrawColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    SDL_SetRenderDrawColor(m_Renderer, r, g, b, a);
}

void Renderer::Clear() {
    SDL_RenderClear(m_Renderer);
}

void Renderer::Present() {
    SDL_RenderPresent(m_Renderer);
}

int Renderer::GetWidth() const {
    int w, h;
    SDL_GetCurrentRenderOutputSize(m_Renderer, &w, &h);
    return w;
}

int Renderer::GetHeight() const {
    int w, h;
    SDL_GetCurrentRenderOutputSize(m_Renderer, &w, &h);
    return h;
}

std::shared_ptr<Texture> Renderer::LoadTexture(const std::string& filepath) {
    SDL_Surface* surface = SDL_LoadBMP(filepath.c_str());
    if (!surface) {
        std::cerr << "SDL_LoadBMP failed: " << SDL_GetError() << std::endl;
        return nullptr;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_Renderer, surface);
    SDL_DestroySurface(surface);

    if (!texture) {
        std::cerr << "SDL_CreateTextureFromSurface failed: " << SDL_GetError() << std::endl;
        return nullptr;
    }

    auto tex = std::make_shared<Texture>(texture);
    m_Textures.push_back(tex);
    return tex;
}

void Renderer::DrawTexture(const Texture& texture, const SDL_FRect* dstRect,
                          const SDL_FRect* srcRect, double angle,
                          const SDL_FPoint* center, int flip) {
    SDL_RenderTextureRotated(m_Renderer, texture.GetSDLTexture(), 
                             srcRect, dstRect, angle, center, static_cast<SDL_FlipMode>(flip));
}

void Renderer::DrawRect(const SDL_FRect& rect) {
    SDL_RenderRect(m_Renderer, &rect);
}

void Renderer::DrawLine(float x1, float y1, float x2, float y2) {
    SDL_RenderLine(m_Renderer, x1, y1, x2, y2);
}

} // namespace Guardian
