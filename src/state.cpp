#include "state.hpp"
#include "utils.hpp"

double State::getEnergy() const {
    double energy = 0.0;
    double m1, m2;
    size_t i, j;
    
    for (i = 0; i < objects_.size(); i++) {
        m1 = objects_[i].getMass();
        Vector2 v1 = objects_[i].getVelocity();
        double v1_norm = v1.norm();

        energy += 0.5 * m1 * v1_norm * v1_norm;

        for (j = i + 1; j < objects_.size(); j++) {
            m2 = objects_[j].getMass();
            
            energy += -GRAVITATIONAL_CONST * m1 * m2 / (objects_[i].getPosi() - objects_[j].getPosi()).norm();
        }
    }

    return energy;
}

Vector2 State::getCOM() const {
    Vector2 com = {0,0};
    double totalMass = 0.0;

    for (auto& obj : objects_) {
        com.x += obj.getMass() * obj.getPosi().x;
        com.y += obj.getMass() * obj.getPosi().y;
        totalMass += obj.getMass();
    }

    com.x /= totalMass;
    com.y /= totalMass;

    return com;
}


double State::getViewX(double x) const {
    return State::win_w / 2 + (x - view_cx_) * view_scale_;
}

double State::getViewY(double y) const {
    return State::win_h / 2 + (y - view_cy_) * view_scale_;
}
