#include "gravity/CentralGravity.hpp"
#include "gravity/J2Gravity.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <iomanip>

int main() {

    constexpr double MU = 3.986004418e14;
    constexpr double RE = 6378137.0;
    constexpr double J2 = 1.08263e-3;
    constexpr double EPS = 1e-10;

    CentralGravity central(MU);
    J2Gravity j2(MU, RE, J2);

    double radius = 7000000.0;

    Eigen::Vector3d r(radius, 0, 0);

    // 1. Central gravity

    Eigen::Vector3d a0 = central.acceleration(r);

    double expected = MU / (radius * radius);

    assert(std::abs(a0.x() + expected) < EPS);
    assert(std::abs(a0.y()) < EPS);
    assert(std::abs(a0.z()) < EPS);

    std::cout << "[OK] Central gravity\n";


    // 2. Inverse square law

    auto aFar = central.acceleration(2.0 * r);

    assert((aFar - a0 / 4.0).norm() < EPS);

    std::cout << "[OK] Inverse square law\n";


    // 3. Zero J2 coefficient

    J2Gravity zeroJ2(MU, RE, 0.0);

    assert(zeroJ2.acceleration(r).norm() < EPS);

    std::cout << "[OK] Zero J2\n";


    // 4. J2 at equator

    auto aJ2 = j2.acceleration(r);

    double expectedJ2 =
        1.5 * J2 * expected *
        std::pow(RE / radius, 2);

    assert(std::abs(aJ2.x() + expectedJ2) < EPS);
    assert(std::abs(aJ2.y()) < EPS);
    assert(std::abs(aJ2.z()) < EPS);

    std::cout << "[OK] Equatorial J2\n";


    // 5. J2 above north pole

    Eigen::Vector3d pole(0, 0, radius);

    auto aPole = j2.acceleration(pole);

    assert(std::abs(aPole.x()) < EPS);
    assert(std::abs(aPole.y()) < EPS);
    assert(std::abs(
        aPole.z() - 2.0 * expectedJ2
    ) < EPS);

    std::cout << "[OK] Polar J2\n";


    // 6. J2 distance dependence

    auto j2Far = j2.acceleration(2.0 * r);

    assert((j2Far - aJ2 / 16.0).norm() < EPS);

    std::cout << "[OK] J2 distance dependence\n";


    // 7. Invalid position

    bool centralException = false;
    bool j2Exception = false;

    try {
        central.acceleration(Eigen::Vector3d::Zero());
    }
    catch (const std::invalid_argument&) {
        centralException = true;
    }

    try {
        j2.acceleration(Eigen::Vector3d::Zero());
    }
    catch (const std::invalid_argument&) {
        j2Exception = true;
    }

    assert(centralException);
    assert(j2Exception);

    std::cout << "[OK] Invalid position\n";


    // Numerical results

    std::cout << std::setprecision(12);

    std::cout << "\nCentral acceleration [m/s^2]:\n"
              << a0 << '\n';

    std::cout << "\nJ2 acceleration [m/s^2]:\n"
              << aJ2 << '\n';

    std::cout << "\nTotal acceleration [m/s^2]:\n"
              << a0 + aJ2 << '\n';

    std::cout << "\nAll gravity tests passed.\n";

    return 0;
}