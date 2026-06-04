#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <vector>

#include "state.hpp"

class Game {
public:
    Game(State&& state) : state_(std::move(state)) {}

    bool init();
    void run();
    void shutdown();

private:
    void handleEvents();
    void manageKeyState();
    void update(float dt);
    void render();

    bool is_running_ = true;

    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;

    float time_accumulator_ = 0.0f;

    State state_;
};