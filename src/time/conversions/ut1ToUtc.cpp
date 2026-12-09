#include "time/conversions/ut1ToUtc.hpp"
#include <stdexcept>
extern "C" {
    #include "sofa.h"
}

Time<Scale::UTC> ut1ToUtc(const Time<Scale::UT1>& ut1, double dut){

    double ut11 = ut1.jdInt();
    double ut12 = ut1.jdFrac();
    double utc1 = 0.0;
    double utc2 = 0.0;

    int status = iauUt1utc(ut11, ut12, dut, &utc1, &utc2);
    if (status != 0) throw std::invalid_argument("UT1 to UTC conversion failed");

    return Time<Scale::UTC>(utc1, utc2);
}