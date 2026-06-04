#include "utils.hpp"

#include <SDL3/SDL.h>
#include <cmath>
#include <sstream>

namespace utils {
    void DrawFilledCircleF(SDL_Renderer* renderer, float cx, float cy, float r) {
        int minY = (int) std::floor(cy - r);
        int maxY = (int) std::ceil(cy + r);

        for (int y = minY; y < maxY; y++) {
            float dy = (float) y - cy;
            float dx = std::sqrt(r * r - dy * dy);

            SDL_RenderLine(renderer, cx - dx, (float) y, cx + dx, (float) y);
        }
    }

    void stringTrim(std::string& s) {
        s.erase(0, s.find_first_not_of(" \t\n\r"));
        s.erase(s.find_last_not_of(" \t\n\r") + 1);
    }

    void stringSplit(const std::string& str, char deli, std::vector<std::string>& res) {
        res.clear();
        
        std::string token;
        std::stringstream ss(str);

        while (std::getline(ss, token, deli)) {
            res.push_back(token);
        }
    }
}