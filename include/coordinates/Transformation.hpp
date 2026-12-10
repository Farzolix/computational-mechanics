#pragma once
#include <Eigen/Dense>
#include "coordinates/State.hpp"
#include <Eigen/Geometry>

//R_B = QR_A + d
//V_B = QV_A + dQR_A + dd

class Transformation {

private:
    Eigen::Matrix3d Q_;
    Eigen::Matrix3d dQ_;
    Eigen::Vector3d d_;
    Eigen::Vector3d dd_;

public:
    Transformation(const Eigen::Matrix3d& Q, const Eigen::Matrix3d& dQ, const Eigen::Vector3d& d, const Eigen::Vector3d& dd);
    State apply(const State& state) const;
    Transformation inverse() const;
    Transformation compose(const Transformation& other) const;

    Eigen::Matrix3d rotation() const {
        return Q_;
    }

    Eigen::Matrix3d rotationRate() const {
        return dQ_;
    }

    Eigen::Quaterniond quaternion() const {
        return Eigen::Quaterniond(Q_);
    }

};