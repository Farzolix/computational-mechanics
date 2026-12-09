#include "time/conversions/taiToTt.hpp"
#include <stdexcept>
extern "C" {
    #include "sofa.h"
}

Time<Scale::TT> taiToTt(const Time<Scale::TAI>& tai){

    double tai1 = tai.jdInt();
    double tai2 = tai.jdFrac();
    double tt1 = 0.0;
    double tt2 = 0.0;

    int status = iauTaitt(tai1, tai2, &tt1, &tt2);
    if (status != 0) throw std::invalid_argument("TAI to TT conversion failed");

    return Time<Scale::TT>(tt1, tt2);
}