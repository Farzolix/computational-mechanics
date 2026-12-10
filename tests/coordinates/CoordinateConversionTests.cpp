#include "coordinates/gcrsToItrs.hpp"
#include "coordinates/itrsToGcrs.hpp"
#include "time/TimeConverter.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <iomanip>

extern "C" {
    #include "sofa.h"
}

int main() {

    EopProvider provider(
        "data/eopc04_20u24.1962-now.txt"
    );

    auto utc = Time<Scale::UTC>::fromCalendar(
        2025, 1, 1, 12, 0, 0.0
    );

    auto transform = gcrsToItrs(utc, provider);

    Eigen::Matrix3d Q = transform.rotation();
    Eigen::Matrix3d dQ = transform.rotationRate();
    Eigen::Matrix3d I = Eigen::Matrix3d::Identity();

    // 1. Orthogonality

    assert((Q.transpose() * Q - I).norm() < 1e-12);

    std::cout << "[OK] Orthogonality\n";


    // 2. Determinant

    assert(std::abs(Q.determinant() - 1.0) < 1e-12);

    std::cout << "[OK] Determinant\n";


    // 3. Rotation matrix comparison with SOFA

    EOP eop = provider.get(utc.mjd());

    TimeConverter converter;

    auto tt = converter.convert<Scale::TT>(
        utc, eop.dut1
    );

    auto ut1 = converter.convert<Scale::UT1>(
        utc, eop.dut1
    );

    double reference[3][3];

    iauC2t06a(
        tt.jdInt(), tt.jdFrac(),
        ut1.jdInt(), ut1.jdFrac(),
        eop.xp, eop.yp,
        reference
    );

    Eigen::Matrix3d Qref;

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            Qref(i, j) = reference[i][j];
        }
    }

    double tolerance =
        2.0 * (std::abs(eop.dx) + std::abs(eop.dy))
        + 1e-12;

    assert((Q - Qref).norm() < tolerance);

    std::cout << "[OK] SOFA comparison\n";


    // 4. Numerical derivative

    constexpr double dt = 1.0;

    Eigen::Matrix3d Qplus =
        gcrsToItrs(utc + dt, provider).rotation();

    Eigen::Matrix3d Qminus =
        gcrsToItrs(utc - dt, provider).rotation();

    Eigen::Matrix3d numericalDQ =
        (Qplus - Qminus) / (2.0 * dt);

    assert((numericalDQ - dQ).norm() < 1e-9);

    std::cout << "[OK] Rotation derivative\n";


    // 5. Satellite state

    State satellite;

    satellite.r = Eigen::Vector3d(7000000, 0, 0);
    satellite.v = Eigen::Vector3d(0, 7500, 0);

    State terrestrial = transform.apply(satellite);

    assert(std::abs(
        terrestrial.r.norm() - satellite.r.norm()
    ) < 1e-6);

    std::cout << "[OK] Distance preservation\n";


    // 6. Inverse transformation

    State restored = itrsToGcrs(utc, provider)
        .apply(terrestrial);

    assert((restored.r - satellite.r).norm() < 1e-6);
    assert((restored.v - satellite.v).norm() < 1e-8);

    std::cout << "[OK] Inverse transformation\n";


    // Print results

    std::cout << std::setprecision(12);

    std::cout << "\nRotation matrix:\n"
              << Q << '\n';

    std::cout << "\nRotation derivative:\n"
              << dQ << '\n';

    std::cout << "\nITRS position [m]:\n"
              << terrestrial.r << '\n';

    std::cout << "\nITRS velocity [m/s]:\n"
              << terrestrial.v << '\n';

    std::cout << "\nAll coordinate tests passed.\n";
        
    // Quaternion tests

    Eigen::Quaterniond q = transform.quaternion();

    assert(std::abs(q.norm() - 1.0) < 1e-12);

    assert((q.toRotationMatrix() - Q).norm() < 1e-12);

    assert((q * satellite.r - Q * satellite.r).norm() < 1e-6);

    std::cout << "[OK] Quaternion\n";
    return 0;
}