#include <SDL3/SDL.h>
#include <vector>
#include <ranges>

#include "object.hpp"
#include "state.hpp"
#include "utils.hpp"

constexpr double GRAVITATIONAL_CONST = 4 * M_PI * M_PI; // Sun mass, AU, year

void Object::calcAccel(State& state, int idx) {
    double d;
    Vector2 diff(0, 0);
    
    accel_ = {0,0};

    for (auto [o_idx, obj] : std::views::enumerate(state.getObjects())) {
        if (idx == o_idx) continue;
        
        diff = obj.posi_ - posi_;
        d = diff.norm();
        if (d < 0.01) d += 0.01;
        
        accel_ += diff * (GRAVITATIONAL_CONST * obj.mass_ / (d * d * d));

    }
}

const double w1 = -std::cbrt(2.0) / (2.0 - std::cbrt(2.0));
const double w0 = 1.0 / (2.0 - std::cbrt(2.0));
const double c1 = w1 / 2.0;
const double c2 = (w0 + w1) / 2.0;

void Object::update(double dt, State& state, int idx) {
    posi_ += velocity_ * (c1 * dt);
    calcAccel(state, idx);
    velocity_ += accel_ * (w1 * dt);
    
    posi_ += velocity_ * (c2 * dt);
    calcAccel(state, idx);
    velocity_ += accel_ * (w0 * dt);

    posi_ += velocity_ * (c2 * dt);
    calcAccel(state, idx);
    velocity_ += accel_ * (w1 * dt);
    
    posi_ += velocity_ * (c1 * dt);
    
}

void Object::render(SDL_Renderer * renderer, const State& state) const {
    SDL_SetRenderDrawColor(renderer, r_, g_, b_, 255);
    utils::DrawFilledCircleF(renderer, state.getViewX(posi_.x), state.getViewY(posi_.y), radius_);
}