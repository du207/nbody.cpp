#include <iostream>
#include <ranges>

#include "game.hpp"
#include "state.hpp"
#include "object.hpp"
#include "utils.hpp"
#include "text.hpp"

bool Game::init() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cout << "SDL_Init failed\n";
        return false;
    }

    window_ = SDL_CreateWindow("N-Body Simulator", state_.win_w, state_.win_h, 0);
    if (!window_) {
        std::cout << "Window creation failed" << std::endl;
        return false;
    }

    renderer_ = SDL_CreateRenderer(window_, nullptr);
    if (!renderer_) {
        std::cout << "Renderer creation failed" << std::endl;
        return false;
    }
   
    if (!TTF_Init()) {
        std::cout << "TTF Initialization failed" << std::endl;
        return false;
    }

    std::string fontPath = std::string(SDL_GetBasePath()) + "../font/NotoSans.ttf";
    state_.setFont(TTF_OpenFont(fontPath.c_str(), 15)); 
    
    if (!state_.getFont()) {
        std::cout << "Font load failed" << std::endl;
        return false;
    }

    return true;
}


void Game::run() {
    Uint64 last = SDL_GetTicks();

    while (is_running_) {
        Uint64 now = SDL_GetTicks();

        float dt = (now - last) / 1000.0f;
        last = now;

        handleEvents();
        manageKeyState();
        update(dt);
        render();
    }
}

void Game::shutdown() {
    TTF_CloseFont(state_.getFont());
    SDL_DestroyRenderer(renderer_);
    SDL_DestroyWindow(window_);
    SDL_Quit();
}

void Game::handleEvents() {
    SDL_Event e;

    while (SDL_PollEvent(&e)) {
        switch (e.type) {
            case SDL_EVENT_QUIT:
                is_running_ = false;
                break;

            case SDL_EVENT_MOUSE_BUTTON_DOWN: {
                double obj_x, obj_y, dx, dy, dist2, r;
                int clicked = -1;
                
                for (const auto& [idx, obj] : std::views::enumerate(state_.getObjects())) {
                    obj_x = state_.getViewX(obj.getPosi().x);
                    obj_y = state_.getViewY(obj.getPosi().y);
                    dx = obj_x - e.button.x;
                    dy  = obj_y - e.button.y;

                    dist2 = dx * dx + dy * dy;
                    r = obj.getRadius();
                    
                    if (dist2 < r * r) {
                        clicked = idx;
                    } 
                }

                state_.setViewMode(clicked);

                break;
            }
            case SDL_EVENT_KEY_DOWN:

                switch (e.key.scancode) {
                case SDL_SCANCODE_PERIOD:
                    if (state_.getTimeScale() >= 100) {
                        state_.incTimeScale(100);
                    } else if (state_.getTimeScale() >= 10) {
                        state_.incTimeScale(10);
                    } else {
                        state_.incTimeScale(1);
                    }
                    break;
                case SDL_SCANCODE_COMMA:
                    if (state_.getTimeScale() <= 10) {
                        state_.incTimeScale(-1);
                    } else if (state_.getTimeScale() <= 100) {
                        state_.incTimeScale(-10);
                    } else {
                        state_.incTimeScale(-100);
                    }
                    break;
                case SDL_SCANCODE_SPACE:
                    state_.togglePlay();
                    break;
                case SDL_SCANCODE_TAB:
                    state_.setViewMode(-2);
                default: break;
                }

                break;
            default: break;
        }
    }
}

void Game::manageKeyState() {
    const bool* state = SDL_GetKeyboardState(nullptr);

    // free view point
    if (state_.getViewMode() == -1) {
        if (state[SDL_SCANCODE_UP]) state_.moveCY(-0.002);
        if (state[SDL_SCANCODE_DOWN]) state_.moveCY(0.002);
        if (state[SDL_SCANCODE_RIGHT]) state_.moveCX(0.002);
        if (state[SDL_SCANCODE_LEFT]) state_.moveCX(-0.002);
    }

    if (state[SDL_SCANCODE_C]) state_.editScale(0.01);
    if (state[SDL_SCANCODE_X]) state_.editScale(-0.01);

}

void Game::update(float dt) {
    time_accumulator_ += dt * (state_.getTimeScale() / 1000.0) * state_.getPlay();
    
    while (time_accumulator_ >= state_.fixed_dt) {
        for (const auto& [idx, obj] : std::views::enumerate(state_.getObjects())) {
            obj.update(state_.fixed_dt, state_, idx);
        }

        time_accumulator_ -= state_.fixed_dt;
    }
}

void Game::render() {
    SDL_SetRenderDrawColor(renderer_, 30, 30, 30, 255);
    SDL_RenderClear(renderer_);

    Vector2 com = state_.getCOM();

    int vm = state_.getViewMode();
    if (vm >= 0) {
        Vector2 posi = state_.getObjects().at(vm).getPosi();
        state_.setCX(posi.x);
        state_.setCY(posi.y);
    } else if (vm == -2) {
        state_.setCX(com.x);
        state_.setCY(com.y);
    }

    // draw COM
    const int com_sz = 5;
    const int com_x = state_.getViewX(com.x);
    const int com_y = state_.getViewY(com.y);

    SDL_SetRenderDrawColor(renderer_, 255, 0, 0, 0);
    SDL_RenderLine(renderer_, com_x - com_sz, com_y - com_sz, com_x + com_sz, com_y + com_sz);
    SDL_RenderLine(renderer_, com_x + com_sz, com_y - com_sz, com_x - com_sz, com_y + com_sz);


    for (const auto& obj : state_.getObjects()) {
        obj.render(renderer_, state_);
    }

    Text energy_text(state_, renderer_, std::to_string(state_.getEnergy()), {255, 255, 255, 0});
    energy_text.render(renderer_, 950 - energy_text.getWidth(), 5);

    Text time_text(state_, renderer_, std::to_string(state_.getTimeScale()), {255, 255, 255, 0});
    time_text.render(renderer_, 50, 5);

    SDL_RenderPresent(renderer_);
}

