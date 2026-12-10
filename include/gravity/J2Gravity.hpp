#pragma once
#include <Eigen/Dense>

class J2Gravity {

private:
    double mu_;
    double radius_;
    double j2_;

public:
    J2Gravity(double mu, double radius, double j2);
    Eigen::Vector3d acceleration(const Eigen::Vector3d& r) const;
};