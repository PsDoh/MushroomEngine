#include "Texture.h"
#include <SDL_image.h>
#include <iostream>

Texture::~Texture() {
    if (texture_) SDL_DestroyTexture(texture_);
}

bool Texture::load(SDL_Renderer* renderer, const std::string& path) {
    if (texture_) {
        SDL_DestroyTexture(texture_);
        texture_ = nullptr;
    }
    SDL_Surface* surface = IMG_Load(path.c_str());
    if (!surface) {
        std::cerr << "Could not load image '" << path << "': " << IMG_GetError() << '\n';
        return false;
    }
    texture_ = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    if (!texture_) {
        std::cerr << "Texture creation failed: " << SDL_GetError() << '\n';
        return false;
    }
    SDL_SetTextureBlendMode(texture_, SDL_BLENDMODE_BLEND);
    return true;
}

void Texture::draw(SDL_Renderer* renderer, const SDL_Rect& dst, const SDL_Rect* src) const {
    if (texture_) SDL_RenderCopy(renderer, texture_, src, &dst);
}
