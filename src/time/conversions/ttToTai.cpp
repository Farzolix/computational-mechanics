#include "time/conversions/ttToTai.hpp"
#include <stdexcept>
extern "C" {
    #include "sofa.h"
}

Time<Scale::TAI> ttToTai(const Time<Scale::TT>& tt){

    double tt1 = tt.jdInt();
    double tt2 = tt.jdFrac();
    double tai1 = 0.0;
    double tai2 = 0.0;

    int status = iauTttai(tt1, tt2, &tai1, &tai2);
    if (status != 0) throw std::invalid_argument("TT to TAI conversion failed");

    return Time<Scale::TAI>(tai1, tai2);
}