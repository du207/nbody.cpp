#pragma once

#include <cmath>

struct Vector2 {
    double x, y;

    Vector2(double _x, double _y): x(_x), y(_y) {}
    

    Vector2 operator+(Vector2 v) const {
        return Vector2(x + v.x, y + v.y);
    }

    Vector2 operator-(Vector2 v) const {
        return Vector2(x - v.x, y - v.y);
    }

    void operator+=(Vector2 v) {
        x = x + v.x;
        y = y + v.y; 
    }

    void operator-=(Vector2 v) {
        x = x - v.x;
        y = y - v.y; 
    }
    
    Vector2 operator*(double n) const {
        return Vector2(x * n, y * n);
    }

    double norm() const {
        return std::sqrt(x*x + y*y);
    }
};
