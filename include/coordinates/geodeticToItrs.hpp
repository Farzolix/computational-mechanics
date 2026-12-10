#pragma once
#include <Eigen/Dense>
#include "coordinates/GeodeticCoordinates.hpp"

Eigen::Vector3d geodeticToItrs(const GeodeticCoordinates& coordinates);