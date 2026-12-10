#include "coordinates/geodeticToItrs.hpp"
#include <stdexcept>
#include <cmath>
#include <numbers>

extern "C" {
    #include "sofa.h"
}

Eigen::Vector3d geodeticToItrs(const GeodeticCoordinates& coordinates) {

    if (!std::isfinite(coordinates.latitude) ||
        !std::isfinite(coordinates.longitude) ||
        !std::isfinite(coordinates.height) ||
        std::abs(coordinates.latitude) > std::numbers::pi / 2.0) {

        throw std::invalid_argument("Invalid geodetic coordinates");
    }
    double xyz[3];
    int status = iauGd2gc(1, coordinates.longitude, coordinates.latitude, coordinates.height, xyz);

    if (status != 0) {
        throw std::invalid_argument("Geodetic to ITRS conversion failed" );
    }
    return Eigen::Vector3d(xyz[0], xyz[1], xyz[2]);
}