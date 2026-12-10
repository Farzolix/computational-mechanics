#include "coordinates/geodeticToItrs.hpp"
#include "coordinates/itrsToGeodetic.hpp"

#include <cassert>
#include <cmath>
#include <numbers>
#include <iostream>

int main() {

    constexpr double PI = std::numbers::pi;
    constexpr double DEG = PI / 180.0;

    // 1. Equator

    auto equator = geodeticToItrs({0, 0, 0});

    assert((equator -
        Eigen::Vector3d(6378137.0, 0, 0)).norm() < 1e-6);

    std::cout << "[OK] Equator\n";


    // 2. North pole

    auto pole = geodeticToItrs({PI / 2, 0, 0});

    assert(std::abs(pole.z() - 6356752.314245) < 1e-5);

    std::cout << "[OK] North pole\n";


    // 3. Height above ellipsoid

    auto elevated = geodeticToItrs({0, 0, 1000});

    assert(std::abs(elevated.x() - 6379137.0) < 1e-6);

    std::cout << "[OK] Height\n";


    // 4. Round trip

    GeodeticCoordinates original{
        55.0 * DEG,
        37.0 * DEG,
        200.0
    };

    auto position = geodeticToItrs(original);
    auto restored = itrsToGeodetic(position);

    assert(std::abs(
        restored.latitude - original.latitude
    ) < 1e-12);

    assert(std::abs(
        restored.longitude - original.longitude
    ) < 1e-12);

    assert(std::abs(
        restored.height - original.height
    ) < 1e-6);

    std::cout << "[OK] Round trip\n";

    std::cout << "\nAll geodetic tests passed.\n";
}