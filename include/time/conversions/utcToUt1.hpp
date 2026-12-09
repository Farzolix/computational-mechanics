#pragma once
#include "time/Time.hpp"

Time<Scale::UT1> utcToUt1 (const Time<Scale::UTC>& utc, double dut); //dut в секундах