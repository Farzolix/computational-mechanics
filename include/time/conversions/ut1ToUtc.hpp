#pragma once
#include "time/Time.hpp"

Time<Scale::UTC> ut1ToUtc(const Time<Scale::UT1>& ut1, double dut);