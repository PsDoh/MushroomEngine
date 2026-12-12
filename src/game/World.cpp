#include "World.h"
#include <SDL_image.h>
#include <algorithm>
#include <cmath>
#include <string>
#include <iostream>

namespace {
constexpr int COIN_FRAME_W = 32;
constexpr int COIN_FRAME_H = 32;
constexpr int FLOWER_FRAME_W = 16;
constexpr int FLOWER_FRAME_H = 16;
constexpr float BG_SCALE = 1.5f;
constexpr int BG_W = 768;
constexpr int BG_H = 648;

// Seven-segment digits, ordered top, upper-right, lower-right, bottom,
// lower-left, upper-left, middle.
const bool DIGITS[10][7] = {
    {1,1,1,1,1,1,0}, {0,1,1,0,0,0,0}, {1,1,0,1,1,0,1},
    {1,1,1,1,0,0,1}, {0,1,1,0,0,1,1}, {1,0,1,1,0,1,1},
    {1,0,1,1,1,1,1}, {1,1,1,0,0,0,0}, {1,1,1,1,1,1,1},
    {1,1,1,1,0,1,1}
};
}

World::~World() {
    if (backgroundTexture_) SDL_DestroyTexture(backgroundTexture_);
    if (coin10Texture_) SDL_DestroyTexture(coin10Texture_);
    if (coin30Texture_) SDL_DestroyTexture(coin30Texture_);
    if (coin50Texture_) SDL_DestroyTexture(coin50Texture_);
    if (fireFlowerTexture_) SDL_DestroyTexture(fireFlowerTexture_);
}

SDL_Texture* World::loadTexture(SDL_Renderer* renderer, const char* path) {
    SDL_Surface* surface = IMG_Load(path);
    if (!surface) {
        std::cerr << "Asset load failed (" << path << "): " << IMG_GetError() << '\n';
        return nullptr;
    }
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    if (texture) {
        SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(texture, SDL_ScaleModeNearest);
    } else {
        std::cerr << "Texture creation failed (" << path << "): " << SDL_GetError() << '\n';
    }
    return texture;
}

void World::initialize(SDL_Renderer* renderer) {
    if (!player_.initialize(renderer)) {
        SDL_Log("One or more Mario sprites failed to load. Check assets/player/.");
    }

    backgroundTexture_ = loadTexture(renderer, "assets/backgrounds/bg_ground.png");
    coin10Texture_ = loadTexture(renderer, "assets/items/coins/spr_coin_10_Strip4.png");
    coin30Texture_ = loadTexture(renderer, "assets/items/coins/spr_coin_30_Strip4.png");
    coin50Texture_ = loadTexture(renderer, "assets/items/coins/spr_coin_50_Strip4.png");
    fireFlowerTexture_ = loadTexture(renderer, "assets/items/powerups/spr_fireflower_Strip2.png");

    // # = solid tile, . = empty space.
    map_ = {
        "................................................................................................",
        "................................................................................................",
        "................................................................................................",
        "................................................................................................",
        "..............###...............................................................................",
        "................................................................................................",
        ".........................####.................................................................",
        "................................................................................................",
        "..........................................................###...................................",
        "................................................................................................",
        "................................................................................................",
        "................................................................................................",
        "................................................................................................",
        "................................................................................................",
        "################################################################################################"
    };
    player_.reset(120.0f, 300.0f);

    // Coins are positioned in small arcs above the route and platforms.
    coins_ = {
        {360, 610, 10, false}, {408, 570, 10, false}, {456, 610, 10, false},
        {720, 565, 10, false}, {768, 525, 30, false}, {816, 565, 10, false},
        {1180, 610, 10, false}, {1228, 570, 10, false}, {1276, 610, 50, false},
        {1660, 610, 10, false}, {1708, 570, 10, false}, {1756, 610, 10, false},
        {2200, 610, 30, false}, {2248, 570, 10, false}, {2296, 610, 10, false},
        {2780, 610, 50, false}, {2828, 570, 10, false}, {2876, 610, 10, false}
    };
}

void World::handleEvent(const SDL_Event& event) { (void)event; }

bool World::collides(const SDL_FRect& rect) const {
    const int left = static_cast<int>(std::floor(rect.x / TILE));
    const int right = static_cast<int>(std::floor((rect.x + rect.w - 0.01f) / TILE));
    const int top = static_cast<int>(std::floor(rect.y / TILE));
    const int bottom = static_cast<int>(std::floor((rect.y + rect.h - 0.01f) / TILE));

    for (int ty = top; ty <= bottom; ++ty) {
        for (int tx = left; tx <= right; ++tx) {
            if (ty < 0 || tx < 0 || ty >= static_cast<int>(map_.size())) continue;
            if (tx >= static_cast<int>(map_[ty].size())) continue;
            if (map_[ty][tx] == '#') return true;
        }
    }
    return false;
}

void World::updateCollectibles(float dt) {
    animationTime_ += dt;
    const SDL_FRect playerBox = player_.bounds();

    for (Coin& coin : coins_) {
        if (coin.collected) continue;
        const SDL_FRect coinBox{coin.x + 7.0f, coin.y + 5.0f, 18.0f, 22.0f};
        if (SDL_HasIntersectionF(&playerBox, &coinBox)) {
            coin.collected = true;
            coinScore_ += 1;
            totalScore_ += coin.value;
        }
    }

    if (!fireFlowerCollected_) {
        const SDL_FRect flowerBox{fireFlowerX_ + 2.0f, fireFlowerY_ + 2.0f, 28.0f, 28.0f};
        if (SDL_HasIntersectionF(&playerBox, &flowerBox)) {
            fireFlowerCollected_ = true;
            hasFireFlower_ = true;
            totalScore_ += 1000;
        }
    }
}

void World::update(float dt) {
    const Uint8* keys = SDL_GetKeyboardState(nullptr);
    player_.update(dt, keys, *this);
    updateCollectibles(dt);

    const float target = player_.x() - 1280.0f * 0.42f;
    cameraX_ += (target - cameraX_) * std::min(1.0f, 7.0f * dt);
    cameraX_ = std::max(0.0f, cameraX_);
}

void World::renderBackground(SDL_Renderer* renderer, int screenWidth, int screenHeight) const {
    if (!backgroundTexture_) return;
    (void)screenHeight;
    const float offset = std::fmod(cameraX_ * 0.25f, static_cast<float>(BG_W));
    const int startX = -static_cast<int>(offset);
    for (int x = startX - BG_W; x < screenWidth + BG_W; x += BG_W) {
        SDL_Rect destination{x, 24, BG_W, BG_H};
        SDL_RenderCopy(renderer, backgroundTexture_, nullptr, &destination);
    }
}

void World::renderCollectibles(SDL_Renderer* renderer) const {
    const int coinFrame = static_cast<int>(animationTime_ / 0.12f) % 4;
    for (const Coin& coin : coins_) {
        if (coin.collected) continue;
        SDL_Texture* texture = coin10Texture_;
        if (coin.value == 30) texture = coin30Texture_;
        if (coin.value == 50) texture = coin50Texture_;
        if (!texture) continue;
        SDL_Rect source{coinFrame * COIN_FRAME_W, 0, COIN_FRAME_W, COIN_FRAME_H};
        SDL_Rect destination{static_cast<int>(coin.x - cameraX_), static_cast<int>(coin.y), 32, 32};
        SDL_RenderCopy(renderer, texture, &source, &destination);
    }

    if (!fireFlowerCollected_ && fireFlowerTexture_) {
        const int frame = static_cast<int>(animationTime_ / 0.30f) % 2;
        SDL_Rect source{frame * FLOWER_FRAME_W, 0, FLOWER_FRAME_W, FLOWER_FRAME_H};
        SDL_Rect destination{static_cast<int>(fireFlowerX_ - cameraX_), static_cast<int>(fireFlowerY_), 32, 32};
        SDL_RenderCopy(renderer, fireFlowerTexture_, &source, &destination);
    }
}

void World::drawNumber(SDL_Renderer* renderer, int value, int x, int y, int scale) {
    std::string digits = std::to_string(std::max(0, value));
    const int digitWidth = 4 * scale;
    const int gap = scale;
    for (char ch : digits) {
        const int digit = ch - '0';
        const int x0 = x;
        const int y0 = y;
        const SDL_Rect segments[7] = {
            {x0 + scale, y0, 2 * scale, scale},
            {x0 + 3 * scale, y0 + scale, scale, 2 * scale},
            {x0 + 3 * scale, y0 + 3 * scale, scale, 2 * scale},
            {x0 + scale, y0 + 5 * scale, 2 * scale, scale},
            {x0, y0 + 3 * scale, scale, 2 * scale},
            {x0, y0 + scale, scale, 2 * scale},
            {x0 + scale, y0 + 2 * scale, 2 * scale, scale}
        };
        SDL_SetRenderDrawColor(renderer, 255, 245, 205, 255);
        for (int i = 0; i < 7; ++i) {
            if (DIGITS[digit][i]) SDL_RenderFillRect(renderer, &segments[i]);
        }
        x += digitWidth + gap;
    }
}

void World::renderHud(SDL_Renderer* renderer) const {
    SDL_Rect panel{18, 16, 260, 58};
    SDL_SetRenderDrawColor(renderer, 20, 45, 65, 175);
    SDL_RenderFillRect(renderer, &panel);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 100);
    SDL_RenderDrawRect(renderer, &panel);

    // Coin indicator.
    if (coin10Texture_) {
        SDL_Rect source{0, 0, COIN_FRAME_W, COIN_FRAME_H};
        SDL_Rect destination{28, 27, 28, 28};
        SDL_RenderCopy(renderer, coin10Texture_, &source, &destination);
    }
    drawNumber(renderer, coinScore_, 62, 29, 3);
    drawNumber(renderer, totalScore_, 164, 29, 3);

    if (hasFireFlower_) {
        SDL_Rect badge{225, 28, 38, 34};
        SDL_SetRenderDrawColor(renderer, 160, 35, 30, 230);
        SDL_RenderFillRect(renderer, &badge);
        if (fireFlowerTexture_) {
            SDL_Rect src{FLOWER_FRAME_W, 0, FLOWER_FRAME_W, FLOWER_FRAME_H};
            SDL_Rect dst{228, 29, 32, 32};
            SDL_RenderCopy(renderer, fireFlowerTexture_, &src, &dst);
        }
    }
}

void World::render(SDL_Renderer* renderer, int screenWidth, int screenHeight) const {
    renderBackground(renderer, screenWidth, screenHeight);

    for (int y = 0; y < static_cast<int>(map_.size()); ++y) {
        for (int x = 0; x < static_cast<int>(map_[y].size()); ++x) {
            if (map_[y][x] != '#') continue;
            SDL_FRect tile{x * static_cast<float>(TILE) - cameraX_, y * static_cast<float>(TILE),
                           static_cast<float>(TILE), static_cast<float>(TILE)};
            if (tile.x + tile.w < 0 || tile.x > screenWidth) continue;
            SDL_SetRenderDrawColor(renderer, 145, 91, 53, 255);
            SDL_RenderFillRectF(renderer, &tile);
            SDL_FRect grass{tile.x, tile.y, tile.w, 9.0f};
            SDL_SetRenderDrawColor(renderer, 70, 180, 65, 255);
            SDL_RenderFillRectF(renderer, &grass);
            SDL_SetRenderDrawColor(renderer, 95, 55, 35, 255);
            SDL_RenderDrawRectF(renderer, &tile);
        }
    }

    renderCollectibles(renderer);
    player_.render(renderer, cameraX_);
    renderHud(renderer);
}
