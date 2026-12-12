#pragma once
#include <SDL.h>
#include <memory>
#include "game/World.h"

class Engine {
public:
    Engine() = default;
    ~Engine();
    bool initialize(const char* title, int width, int height);
    void run();
private:
    void processEvents();
    void update(float dt);
    void render();
    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    bool running_ = false;
    int width_ = 1280;
    int height_ = 720;
    World world_;
};
