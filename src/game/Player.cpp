#include "Player.h"
#include "World.h"
#include <SDL_image.h>
#include <algorithm>
#include <cmath>
#include <iostream>

namespace {
constexpr float WALK_SPEED = 190.0f;
constexpr float RUN_SPEED = 280.0f;
constexpr float ACCEL = 1700.0f;
constexpr float FRICTION = 2100.0f;
constexpr float GRAVITY = 1450.0f;
constexpr float JUMP_SPEED = 555.0f;
constexpr float DRAW_SCALE = 2.0f;
constexpr int FRAME_W = 16;
constexpr int FRAME_H = 32;

int getHorizontalFrameCount(SDL_Texture* texture) {
    if (!texture) return 1;

    int width = 0;
    int height = 0;
    if (SDL_QueryTexture(texture, nullptr, nullptr, &width, &height) != 0) {
        return 1;
    }

    if (width < FRAME_W || height < FRAME_H) return 1;
    return std::max(1, width / FRAME_W);
}
}

Player::~Player() {
    if (idleTexture_) SDL_DestroyTexture(idleTexture_);
    if (walkTexture_) SDL_DestroyTexture(walkTexture_);
    if (runTexture_) SDL_DestroyTexture(runTexture_);
    if (jumpTexture_) SDL_DestroyTexture(jumpTexture_);
    if (duckTexture_) SDL_DestroyTexture(duckTexture_);
}

bool Player::loadSheet(SDL_Renderer* renderer, SDL_Texture*& target, const std::string& path) {
    SDL_Surface* surface = IMG_Load(path.c_str());
    if (!surface) {
        std::cerr << "Sprite load failed (" << path << "): " << IMG_GetError() << '\n';
        return false;
    }

    target = SDL_CreateTextureFromSurface(renderer, surface);
    const int imageWidth = surface->w;
    const int imageHeight = surface->h;
    SDL_FreeSurface(surface);

    if (!target) {
        std::cerr << "Sprite texture failed (" << path << "): " << SDL_GetError() << '\n';
        return false;
    }

    SDL_SetTextureBlendMode(target, SDL_BLENDMODE_BLEND);
    SDL_SetTextureScaleMode(target, SDL_ScaleModeNearest);

    if (imageWidth < FRAME_W || imageHeight < FRAME_H) {
        std::cerr << "Sprite sheet is smaller than one Mario frame (" << path
                  << "): " << imageWidth << "x" << imageHeight << '\n';
        return false;
    }

    if (imageWidth % FRAME_W != 0) {
        std::cerr << "Warning: sprite sheet width is not a multiple of "
                  << FRAME_W << " pixels (" << path << ").\n";
    }

    return true;
}

bool Player::initialize(SDL_Renderer* renderer) {
    const bool a = loadSheet(renderer, idleTexture_, "assets/player/spr_mario_small_idle_Strip1.png");
    const bool b = loadSheet(renderer, walkTexture_, "assets/player/spr_mario_small_walk_Strip2.png");
    const bool c = loadSheet(renderer, runTexture_, "assets/player/spr_mario_small_run_Strip2.png");
    const bool d = loadSheet(renderer, jumpTexture_, "assets/player/spr_mario_small_jump_Strip1.png");
    const bool e = loadSheet(renderer, duckTexture_, "assets/player/spr_mario_small_duck_Strip1.png");
    return a && b && c && d && e;
}

void Player::reset(float x, float y) {
    x_ = x;
    y_ = y;
    vx_ = 0.0f;
    vy_ = 0.0f;
    grounded_ = false;
    ducking_ = false;
    jumpWasDown_ = false;
    animation_ = Animation::Idle;
    frame_ = 0;
    animationTimer_ = 0.0f;
}

SDL_FRect Player::bounds() const {
    // Keep Mario's feet anchored when changing to the duck pose.
    if (ducking_) return SDL_FRect{x_ + 2.0f, y_ + 30.0f, 20.0f, 26.0f};
    return SDL_FRect{x_ + 2.0f, y_ + 10.0f, 20.0f, 46.0f};
}

void Player::selectAnimation(float dt, bool moving, bool sprinting, bool jumping, bool ducking) {
    Animation next = Animation::Idle;
    if (ducking) next = Animation::Duck;
    else if (jumping) next = Animation::Jump;
    else if (moving && sprinting) next = Animation::Run;
    else if (moving) next = Animation::Walk;

    if (next != animation_) {
        animation_ = next;
        frame_ = 0;
        animationTimer_ = 0.0f;
    }

    SDL_Texture* activeTexture = idleTexture_;
    switch (animation_) {
        case Animation::Idle: activeTexture = idleTexture_; break;
        case Animation::Walk: activeTexture = walkTexture_; break;
        case Animation::Run: activeTexture = runTexture_; break;
        case Animation::Jump: activeTexture = jumpTexture_; break;
        case Animation::Duck: activeTexture = duckTexture_; break;
    }

    const int frameCount = getHorizontalFrameCount(activeTexture);
    if (frameCount <= 1) {
        frame_ = 0;
        animationTimer_ = 0.0f;
        return;
    }

    float interval = 0.30f;
    if (animation_ == Animation::Walk) interval = 0.18f;
    if (animation_ == Animation::Run) interval = 0.105f;
    if (animation_ == Animation::Idle) interval = 0.32f;

    // Consume every elapsed frame interval so animation remains stable
    // even when the game briefly drops below its target frame rate.
    animationTimer_ += std::max(0.0f, dt);
    while (animationTimer_ >= interval) {
        animationTimer_ -= interval;
        frame_ = (frame_ + 1) % frameCount;
    }

    frame_ = std::clamp(frame_, 0, frameCount - 1);
}

void Player::update(float dt, const Uint8* keys, const World& world) {
    const bool left = keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT];
    const bool right = keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT];
    const bool sprinting = keys[SDL_SCANCODE_LSHIFT] || keys[SDL_SCANCODE_RSHIFT];
    const bool jumpDown = keys[SDL_SCANCODE_SPACE] || keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP];
    const bool down = keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN];

    float direction = 0.0f;
    if (left) direction -= 1.0f;
    if (right) direction += 1.0f;

    ducking_ = down && grounded_ && direction == 0.0f;

    if (direction != 0.0f && !ducking_) {
        const float maxSpeed = sprinting ? RUN_SPEED : WALK_SPEED;
        vx_ += direction * ACCEL * dt;
        vx_ = std::clamp(vx_, -maxSpeed, maxSpeed);
        facingRight_ = direction > 0.0f;
    } else {
        const float amount = FRICTION * dt;
        if (vx_ > 0.0f) vx_ = std::max(0.0f, vx_ - amount);
        else vx_ = std::min(0.0f, vx_ + amount);
    }

    if (jumpDown && !jumpWasDown_ && grounded_ && !ducking_) {
        vy_ = -JUMP_SPEED;
        grounded_ = false;
    }
    jumpWasDown_ = jumpDown;

    vy_ += GRAVITY * dt;
    vy_ = std::min(vy_, 950.0f);

    // Horizontal collision.
    x_ += vx_ * dt;
    if (world.collides(bounds())) {
        if (vx_ > 0.0f) {
            while (world.collides(bounds())) x_ -= 1.0f;
        } else if (vx_ < 0.0f) {
            while (world.collides(bounds())) x_ += 1.0f;
        }
        vx_ = 0.0f;
    }

    // Vertical collision.
    y_ += vy_ * dt;
    grounded_ = false;
    if (world.collides(bounds())) {
        if (vy_ > 0.0f) {
            while (world.collides(bounds())) y_ -= 1.0f;
            grounded_ = true;
        } else if (vy_ < 0.0f) {
            while (world.collides(bounds())) y_ += 1.0f;
        }
        vy_ = 0.0f;
    }

    if (y_ > 2000.0f) {
        reset(120.0f, 300.0f);
    }

    const bool moving = std::abs(vx_) > 8.0f;
    selectAnimation(dt, moving, sprinting && moving, !grounded_, ducking_);
}

void Player::render(SDL_Renderer* renderer, float cameraX) const {
    SDL_Texture* texture = idleTexture_;
    switch (animation_) {
        case Animation::Idle: texture = idleTexture_; break;
        case Animation::Walk: texture = walkTexture_; break;
        case Animation::Run: texture = runTexture_; break;
        case Animation::Jump: texture = jumpTexture_; break;
        case Animation::Duck: texture = duckTexture_; break;
    }

    if (!texture) return;

    const int frameCount = getHorizontalFrameCount(texture);
    const int safeFrame = std::clamp(frame_, 0, frameCount - 1);
    SDL_Rect source{safeFrame * FRAME_W, 0, FRAME_W, FRAME_H};
    SDL_FRect destination{x_ - cameraX - 4.0f, y_ - 8.0f,
                          FRAME_W * DRAW_SCALE, FRAME_H * DRAW_SCALE};

    const SDL_RendererFlip flip = facingRight_ ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL;
    SDL_RenderCopyExF(renderer, texture, &source, &destination, 0.0, nullptr, flip);
}
