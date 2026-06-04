#pragma once

#include <vector>
#include <SDL3_ttf/SDL_ttf.h>

#include "object.hpp"

class State {
public:
    double fixed_dt = 1.0/1000.0;
    int win_w = 1000;
    int win_h = 1000;

    static constexpr double GRAVITATIONAL_CONST = 4 * M_PI * M_PI; // Sun mass, AU, year

    std::vector<Object>& getObjects() { return objects_; }  

    template<typename... Args>
    void addObject(Args&&... args) {
        objects_.emplace_back(std::forward<Args>(args)...);
    }

    double getEnergy() const;
    Vector2 getCOM() const;
    
    double getViewX(double x) const;
    double getViewY(double y) const;

    void setCX(double cx) { view_cx_ = cx; }
    void setCY(double cy) { view_cy_ = cy; }

    void moveCX(double dx) { view_cx_ += dx; }
    void moveCY(double dy) { view_cy_ += dy; }
    void setScale(double s) {view_scale_ = std::max(s, 0.1); }
    void editScale(double ds) { view_scale_ = std::max(view_scale_ + ds, 0.1); }

    int getViewMode() const { return view_mode_; }
    void setViewMode(int vm) {
        if (vm < -2) throw "Unexpected view mode number";
        view_mode_ = vm;
    }

    int getTimeScale() const { return time_scale_; }
    void setTimeScale(int d) { time_scale_ = std::max(d, 1); }
    void incTimeScale(int d) { time_scale_ = std::max(time_scale_ + d, 1); }

    bool getPlay() const { return play_; }
    void togglePlay() { play_ = !play_; }

    TTF_Font* getFont() const { return font_; }
    void setFont(TTF_Font* f) { font_ = f; }

private:
       
    std::vector<Object> objects_;

    int view_mode_ = -1; // -2: COM view, -1: free view, 0~: center object's id
    double view_cx_ = 0.0;
    double view_cy_ = 0.0;
    double view_scale_ = 100.0;
    
    int time_scale_ = 1000;
    bool play_ = false;

    TTF_Font* font_ = nullptr;
};