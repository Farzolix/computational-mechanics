#include "time/conversions/taiToUtc.hpp"
#include <stdexcept>
extern "C" {
    #include "sofa.h"
}

Time<Scale::UTC> taiToUtc(const Time<Scale::TAI>& tai){

    double tai1 = tai.jdInt();
    double tai2 = tai.jdFrac();
    double utc1 = 0.0;
    double utc2 = 0.0;

    int status = iauTaiutc(tai1, tai2, &utc1, &utc2);
    if (status != 0) throw std::invalid_argument("TAI to UTC conversion failed");

    return Time<Scale::UTC>(utc1, utc2);
}