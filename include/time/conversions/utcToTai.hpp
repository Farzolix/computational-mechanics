#pragma once
#include "time/Time.hpp"

Time<Scale::TAI> utcToTai(const Time<Scale::UTC>& utc);