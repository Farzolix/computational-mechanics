#include "gravity/J2Gravity.hpp"
#include <cmath>
#include <stdexcept>

J2Gravity::J2Gravity(double mu, double radius,double j2)  : mu_(mu), radius_(radius), j2_(j2){
    if (!std::isfinite(mu_) || mu_ <= 0.0 ||
        !std::isfinite(radius_) || radius_ <= 0.0 ||
        !std::isfinite(j2_)) {
        throw std::invalid_argument("Invalid J2 gravity parameters");
    }
}

Eigen::Vector3d J2Gravity::acceleration(const Eigen::Vector3d& r) const {

    double distance = r.norm();
    if (!std::isfinite(distance) || distance <= 0.0) {
        throw std::invalid_argument("Invalid position vector");
    }

    double r2 = r.squaredNorm();
    double r5 = r2 * r2 * distance;
    double z2 = r.z() * r.z();
    double factor = 1.5 * j2_ * mu_ * radius_ * radius_ / r5;
    double k = 5.0 * z2 / r2;

    return factor * Eigen::Vector3d(r.x() * (k - 1.0), r.y() * (k - 1.0), r.z() * (k - 3.0));
}