#include "time/taiMinusUtc.hpp"
#include <stdexcept>
extern "C" {
    #include "sofa.h"
}

double taiMinusUtc(double mjd) {

    int year = 0;
    int month = 0;
    int day = 0;
    double fd = 0.0;

    int status = iauJd2cal(2400000.5, mjd, &year, &month, &day, &fd);

    if (status != 0) {
        throw std::invalid_argument("Invalid MJD");
    }

    double deltaAT = 0.0;
    status = iauDat(year, month, day, fd, &deltaAT);

    if (status != 0) {
        throw std::invalid_argument("TAI-UTC calculation failed");
    }

    return deltaAT;
}