#pragma once

#include <SDL3/SDL.h>
#include <memory>
#include <string>
#include <vector>

namespace Guardian {

class Texture;

class Renderer {
public:
    explicit Renderer(SDL_Window* window);
    ~Renderer();

    void BeginFrame();
    void EndFrame();

    void SetDrawColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);
    void Clear();
    void Present();

    SDL_Renderer* GetSDLRenderer() const { return m_Renderer; }
    int GetWidth() const;
    int GetHeight() const;

    std::shared_ptr<Texture> LoadTexture(const std::string& filepath);
    void DrawTexture(const Texture& texture, const SDL_FRect* dstRect = nullptr, 
                     const SDL_FRect* srcRect = nullptr, double angle = 0.0,
                     const SDL_FPoint* center = nullptr, int flip = 0);

    void DrawRect(const SDL_FRect& rect);
    void DrawLine(float x1, float y1, float x2, float y2);

private:
    SDL_Renderer* m_Renderer = nullptr;
    std::vector<std::shared_ptr<Texture>> m_Textures;
};

} // namespace Guardian
