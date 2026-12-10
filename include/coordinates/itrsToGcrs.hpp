#pragma once
#include "coordinates/gcrsToItrs.hpp"

Transformation itrsToGcrs(const Time<Scale::UTC>& utc, const EopProvider& provider);