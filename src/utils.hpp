#pragma once

#include <SDL3/SDL.h>
#include <string>
#include <vector>

namespace utils {
    void DrawFilledCircleF(SDL_Renderer* renderer, float cx, float cy, float r);

    void stringTrim(std::string& s);

    void stringSplit(const std::string& str, char deli, std::vector<std::string>& arr);
}