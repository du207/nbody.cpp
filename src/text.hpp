#pragma once

#include <string>
#include <SDL3/SDL.h>

#include "state.hpp"

class Text {
public:
    Text(const State& state, SDL_Renderer* renderer, std::string str, SDL_Color color);
    ~Text() { SDL_DestroyTexture(texture_); }

    void render(SDL_Renderer* renderer, float x, float y);

    float getWidth() const { return texture_->w; }
    float getHeight() const { return texture_->h; }


private:
    SDL_Texture* texture_ = nullptr;

};