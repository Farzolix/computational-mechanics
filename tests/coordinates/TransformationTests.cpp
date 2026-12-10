#include "coordinates/Transformation.hpp"

#include <cassert>
#include <iostream>

int main() {

    constexpr double EPS = 1e-10;

    Eigen::Matrix3d I = Eigen::Matrix3d::Identity();
    Eigen::Matrix3d Z = Eigen::Matrix3d::Zero();
    Eigen::Vector3d zero = Eigen::Vector3d::Zero();

    State state;
    state.r = Eigen::Vector3d(1, 2, 3);
    state.v = Eigen::Vector3d(4, 5, 6);

    // 1. Identity transformation

    Transformation identity(I, Z, zero, zero);

    State result = identity.apply(state);

    assert((result.r - state.r).norm() < EPS);
    assert((result.v - state.v).norm() < EPS);

    std::cout << "[OK] Identity\n";


    // 2. Translation

    Eigen::Vector3d d(10, 20, 30);
    Eigen::Vector3d dd(1, 2, 3);

    Transformation translation(I, Z, d, dd);

    result = translation.apply(state);

    assert((result.r - state.r - d).norm() < EPS);
    assert((result.v - state.v - dd).norm() < EPS);

    std::cout << "[OK] Translation\n";


    // 3. Rotation by 90 degrees around Oz

    Eigen::Matrix3d Q;

    Q << 0, -1, 0,
         1,  0, 0,
         0,  0, 1;

    Transformation rotation(Q, Z, zero, zero);

    result = rotation.apply(state);

    assert((result.r -
        Eigen::Vector3d(-2, 1, 3)).norm() < EPS);

    assert((result.v -
        Eigen::Vector3d(-5, 4, 6)).norm() < EPS);

    std::cout << "[OK] Rotation\n";


    // 4. Time-dependent transformation

    Eigen::Matrix3d dQ;

    dQ << -2,  0, 0,
           0, -2, 0,
           0,  0, 0;

    Transformation T(Q, dQ, d, dd);

    result = T.apply(state);

    assert((result.r -
        Eigen::Vector3d(8, 21, 33)).norm() < EPS);

    assert((result.v -
        Eigen::Vector3d(-6, 2, 9)).norm() < EPS);

    std::cout << "[OK] Time-dependent transformation\n";


    // 5. Inverse transformation

    State restored = T.inverse().apply(result);

    assert((restored.r - state.r).norm() < EPS);
    assert((restored.v - state.v).norm() < EPS);

    std::cout << "[OK] Inverse\n";


    // 6. Composition

    Eigen::Matrix3d Q2;

    Q2 << 1, 0,  0,
          0, 0, -1,
          0, 1,  0;

    Transformation T2(Q2, Z, d, dd);

    State sequential = T2.apply(T.apply(state));

    State composed = T2.compose(T).apply(state);

    assert((sequential.r - composed.r).norm() < EPS);
    assert((sequential.v - composed.v).norm() < EPS);

    std::cout << "[OK] Composition\n";


    // 7. Composition with inverse

    result = T.inverse().compose(T).apply(state);

    assert((result.r - state.r).norm() < EPS);
    assert((result.v - state.v).norm() < EPS);

    std::cout << "[OK] Composition with inverse\n";

    std::cout << "\nAll Transformation tests passed.\n";

    return 0;
}