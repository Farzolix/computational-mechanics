#include "coordinates/Transformation.hpp"

Transformation::Transformation(const Eigen::Matrix3d& Q, const Eigen::Matrix3d& dQ, const Eigen::Vector3d& d, const Eigen::Vector3d& dd)
    : Q_(Q), dQ_(dQ), d_(d), dd_(dd)
{}

State Transformation::apply(const State& state) const {
    State result;
    result.r = Q_ * state.r + d_;
    result.v = Q_ * state.v + dQ_ * state.r + dd_;
    return result;
}

Transformation Transformation::inverse() const {

    Eigen::Matrix3d invQ = Q_.transpose();
    Eigen::Matrix3d invdQ = dQ_.transpose();
    Eigen::Vector3d invD = -invQ * d_;
    Eigen::Vector3d invdD = -(invdQ * d_ + invQ * dd_);

    return Transformation(invQ, invdQ, invD, invdD);
}

Transformation Transformation::compose(const Transformation& other) const {

    Eigen::Matrix3d Q = Q_ * other.Q_;
    Eigen::Matrix3d dQ = dQ_ * other.Q_ + Q_ * other.dQ_;
    Eigen::Vector3d d = Q_ * other.d_ + d_;
    Eigen::Vector3d dd = dQ_ * other.d_ + Q_ * other.dd_ + dd_;

    return Transformation(Q, dQ, d, dd);
}