#pragma once
#include "time/Time.hpp"

Time<Scale::UTC> taiToUtc(const Time<Scale::TAI>& tai);