#include "text.hpp"

#include <SDL3_ttf/SDL_ttf.h>
#include <iostream>


Text::Text(const State& state, SDL_Renderer* renderer, std::string str, SDL_Color color) {
    SDL_Surface* surface = TTF_RenderText_Blended(state.getFont(), str.c_str(), 0, color);
    
    if (!surface) {
        std::cout << "Text surface creation failed" << std::endl;
        return;
    }

    texture_ = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);

    if (!texture_) {
        std::cout << "Text texture creation failed" << std::endl;
        SDL_DestroyTexture(texture_);
        return;
    } 

}

void Text::render(SDL_Renderer* renderer, float x, float y) {
    SDL_FRect dst;
    SDL_GetTextureSize(texture_, &dst.w, &dst.h);
    dst.x = x; dst.y = y;

    SDL_RenderTexture(renderer, texture_, NULL, &dst);
}
