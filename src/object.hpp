#pragma once

#include <SDL3/SDL.h>
#include "vector2.hpp"

class State;

class Object {
public:
    void update(double dt, State& state, int idx);
    void render(SDL_Renderer * renderer, const State& state) const;

    Object(double mass, double radius, Vector2 init_posi, Vector2 init_velocity, 
        int r = 255, int g = 255, int b = 255)
        : mass_(mass), radius_(radius),
        posi_(init_posi), velocity_(init_velocity), accel_(0, 0),
        r_(r), g_(g), b_(b) {};

    double getMass() const { return mass_; }
    double getRadius() const { return radius_; }
    Vector2 getPosi() const { return posi_; }
    Vector2 getVelocity() const { return velocity_; }


private:
    double mass_; // Sun mass
    double radius_;

    Vector2 posi_; // AU
    Vector2 velocity_; // AU / year
    Vector2 accel_; // AU / year^2

    int r_, g_, b_;

    void calcAccel(State& state, int idx);
};

