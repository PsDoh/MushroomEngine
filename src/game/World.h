#pragma once
#include <SDL.h>
#include <vector>
#include <string>
#include "Player.h"

class World {
public:
    ~World();
    void initialize(SDL_Renderer* renderer);
    void handleEvent(const SDL_Event& event);
    void update(float dt);
    void render(SDL_Renderer* renderer, int screenWidth, int screenHeight) const;
    bool collides(const SDL_FRect& rect) const;

private:
    struct Coin {
        float x = 0.0f;
        float y = 0.0f;
        int value = 10;
        bool collected = false;
    };

    static constexpr int TILE = 48;
    std::vector<std::string> map_;
    std::vector<Coin> coins_;
    Player player_;

    SDL_Texture* backgroundTexture_ = nullptr;
    SDL_Texture* coin10Texture_ = nullptr;
    SDL_Texture* coin30Texture_ = nullptr;
    SDL_Texture* coin50Texture_ = nullptr;
    SDL_Texture* fireFlowerTexture_ = nullptr;

    float cameraX_ = 0.0f;
    float animationTime_ = 0.0f;
    int coinScore_ = 0;
    int totalScore_ = 0;
    bool hasFireFlower_ = false;
    bool fireFlowerCollected_ = false;
    float fireFlowerX_ = 1110.0f;
    float fireFlowerY_ = 640.0f;

    SDL_Texture* loadTexture(SDL_Renderer* renderer, const char* path);
    void updateCollectibles(float dt);
    void renderBackground(SDL_Renderer* renderer, int screenWidth, int screenHeight) const;
    void renderCollectibles(SDL_Renderer* renderer) const;
    void renderHud(SDL_Renderer* renderer) const;
    static void drawNumber(SDL_Renderer* renderer, int value, int x, int y, int scale);
};
