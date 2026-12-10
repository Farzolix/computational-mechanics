#include "gravity/CentralGravity.hpp"
#include <stdexcept>
#include <cmath>

CentralGravity::CentralGravity(double mu) : mu_(mu){
    if (!std::isfinite(mu_) || mu_ <= 0.0) {
        throw std::invalid_argument("Invalid gravitational parameter");
    }
}

Eigen::Vector3d CentralGravity::acceleration(const Eigen::Vector3d& r) const {

    double radius = r.norm();
    if (!std::isfinite(radius) || radius <= 0.0) {
        throw std::invalid_argument("Invalid position vector");
    }

    return -mu_ * r / (radius * radius * radius);
}