#pragma once

#include "coordinates/Transformation.hpp"
#include "time/Time.hpp"
#include "time/eop/EopProvider.hpp"

Transformation gcrsToItrs(const Time<Scale::UTC>& utc, const EopProvider& provider);