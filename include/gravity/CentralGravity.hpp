#pragma once
#include <Eigen/Dense>

class CentralGravity {

private:
    double mu_;

public:
    explicit CentralGravity(double mu);
    Eigen::Vector3d acceleration(const Eigen::Vector3d& r) const;
};