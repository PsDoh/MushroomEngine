#pragma once
#include <SDL.h>
#include <string>

class Texture {
public:
    Texture() = default;
    ~Texture();
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    bool load(SDL_Renderer* renderer, const std::string& path);
    void draw(SDL_Renderer* renderer, const SDL_Rect& dst, const SDL_Rect* src = nullptr) const;
    bool valid() const { return texture_ != nullptr; }
private:
    SDL_Texture* texture_ = nullptr;
};
