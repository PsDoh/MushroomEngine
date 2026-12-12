#pragma once
#include <SDL.h>
#include <string>

class World;

class Player {
public:
    Player() = default;
    ~Player();
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    bool initialize(SDL_Renderer* renderer);
    void reset(float x, float y);
    void update(float dt, const Uint8* keys, const World& world);
    void render(SDL_Renderer* renderer, float cameraX) const;
    SDL_FRect bounds() const;
    float x() const { return x_; }
    float y() const { return y_; }

private:
    bool loadSheet(SDL_Renderer* renderer, SDL_Texture*& target, const std::string& path);
    void selectAnimation(float dt, bool moving, bool sprinting, bool jumping, bool ducking);

    SDL_Texture* idleTexture_ = nullptr;
    SDL_Texture* walkTexture_ = nullptr;
    SDL_Texture* runTexture_ = nullptr;
    SDL_Texture* jumpTexture_ = nullptr;
    SDL_Texture* duckTexture_ = nullptr;

    float x_ = 100.0f, y_ = 100.0f;
    float vx_ = 0.0f, vy_ = 0.0f;
    float w_ = 24.0f, h_ = 48.0f;
    bool grounded_ = false;
    bool facingRight_ = true;
    bool jumpWasDown_ = false;
    bool ducking_ = false;

    enum class Animation { Idle, Walk, Run, Jump, Duck };
    Animation animation_ = Animation::Idle;
    int frame_ = 0;
    float animationTimer_ = 0.0f;
};
