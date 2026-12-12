
#include "Engine.h"

#include <SDL_image.h>
#include <iostream>

Engine::~Engine() {
    if (renderer_) {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
    }

    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }

    IMG_Quit();
    SDL_Quit();
}

bool Engine::initialize(const char* title, int width, int height) {
    width_ = width;
    height_ = height;

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
        return false;
    }

    if ((IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG) == 0) {
        std::cerr << "SDL_image PNG init failed: "
                  << IMG_GetError() << '\n';
        return false;
    }

    window_ = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width_,
        height_,
        SDL_WINDOW_SHOWN
    );

    if (!window_) {
        std::cerr << "Window creation failed: " << SDL_GetError() << '\n';
        return false;
    }

    renderer_ = SDL_CreateRenderer(
        window_,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!renderer_) {
        renderer_ = SDL_CreateRenderer(
            window_,
            -1,
            SDL_RENDERER_SOFTWARE
        );
    }

    if (!renderer_) {
        std::cerr << "Renderer creation failed: " << SDL_GetError() << '\n';
        return false;
    }

    SDL_RenderSetLogicalSize(renderer_, width_, height_);
    SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);

    world_.initialize(renderer_);

    running_ = true;
    return true;
}

void Engine::processEvents() {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running_ = false;
        }

        if (event.type == SDL_KEYDOWN &&
            event.key.keysym.sym == SDLK_ESCAPE) {
            running_ = false;
        }

        world_.handleEvent(event);
    }
}

void Engine::update(float dt) {
    world_.update(dt);
}

void Engine::render() {
    SDL_SetRenderDrawColor(renderer_, 112, 190, 245, 255);
    SDL_RenderClear(renderer_);

    world_.render(renderer_, width_, height_);

    SDL_RenderPresent(renderer_);
}

void Engine::run() {
    constexpr float fixedStep = 1.0f / 120.0f;

    Uint64 previous = SDL_GetPerformanceCounter();
    double accumulator = 0.0;

    while (running_) {
        processEvents();

        const Uint64 now = SDL_GetPerformanceCounter();

        const double frameTime =
            static_cast<double>(now - previous) /
            static_cast<double>(SDL_GetPerformanceFrequency());

        previous = now;

        accumulator += (frameTime > 0.25 ? 0.25 : frameTime);

        while (accumulator >= fixedStep) {
            update(fixedStep);
            accumulator -= fixedStep;
        }

        render();
    }
}
