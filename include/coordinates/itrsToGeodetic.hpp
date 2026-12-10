#pragma once

#include <Eigen/Dense>
#include "coordinates/GeodeticCoordinates.hpp"

GeodeticCoordinates itrsToGeodetic(const Eigen::Vector3d& position);