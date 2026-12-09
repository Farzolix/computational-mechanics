#include "time/conversions/utcToTai.hpp"
#include <stdexcept>
extern "C" {
    #include "sofa.h"
}

Time<Scale::TAI> utcToTai(const Time<Scale::UTC>& utc){

    double utc1 = utc.jdInt();
    double utc2 = utc.jdFrac();
    double tai1 = 0.0;
    double tai2 = 0.0;

    int status = iauUtctai(utc1, utc2, &tai1, &tai2);
    if (status != 0) throw std::invalid_argument("UTC to TAI conversion failed");

    return Time<Scale::TAI>(tai1, tai2);
}