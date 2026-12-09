#include "time/conversions/utcToUt1.hpp"
#include <stdexcept>
extern "C" {
    #include "sofa.h"
}

Time<Scale::UT1> utcToUt1(const Time<Scale::UTC>& utc, double dut){

    double utc1 = utc.jdInt();
    double utc2 = utc.jdFrac();
    double ut11 = 0.0;
    double ut12 = 0.0;

    int status = iauUtcut1(utc1, utc2, dut, &ut11, &ut12);
    if (status != 0) throw std::invalid_argument("UTC to UT1 conversion failed");

    return Time<Scale::UT1>(ut11, ut12);
}