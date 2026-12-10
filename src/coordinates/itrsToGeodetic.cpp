#include "coordinates/itrsToGeodetic.hpp"
#include <stdexcept>

extern "C" {
    #include "sofa.h"
}

GeodeticCoordinates itrsToGeodetic(const Eigen::Vector3d& position) {
    if (!position.allFinite() || position.isZero(0.0)) {
        throw std::invalid_argument("Invalid ITRS position");
    }

    double xyz[3] = {position.x(), position.y(), position.z()};
    GeodeticCoordinates result{};
    int status = iauGc2gd(1, xyz, &result.longitude, &result.latitude, &result.height);

    if (status != 0) {
        throw std::invalid_argument("ITRS to geodetic conversion failed");
    }

    return result;
}