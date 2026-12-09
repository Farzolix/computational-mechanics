#include "time/conversions/ttToTdb.hpp"
#include "time/conversions/ttToTai.hpp"
#include "time/conversions/taiToUtc.hpp"
#include "time/conversions/utcToUt1.hpp"
#include <cmath>
#include <stdexcept>
extern "C" {
    #include "sofa.h"
}

Time<Scale::TDB> ttToTdb(const Time<Scale::TT>& tt, double elong, double u, double v, double dut){ //топоцентрический (станция)
    //elong - восточная долгота наблюдателя, рад
    //u - расстояние до оси вращения Землиб км
    //v - расстояни к северу от плоскости экватораб км

    Time<Scale::TAI> tai = ttToTai(tt);
    Time<Scale::UTC> utc = taiToUtc(tai);
    Time<Scale::UT1> ut1 = utcToUt1(utc, dut);
    
    double tt1 = tt.jdInt();
    double tt2 = tt.jdFrac();
    double ut = std::fmod(ut1.jdFrac() + 0.5, 1.0);


    double dtr = iauDtdb(tt1, tt2, ut, elong, u, v);

    double tdb1 = 0.0;
    double tdb2 = 0.0;

    int status = iauTttdb(tt1, tt2, dtr, &tdb1, &tdb2);
    if (status != 0) throw std::invalid_argument("TT to TDB conversion failed");

    return Time<Scale::TDB>(tdb1, tdb2);

}

Time<Scale::TDB> ttToTdb(const Time<Scale::TT>& tt){ //геоцентрический

    double tt1 = tt.jdInt();
    double tt2 = tt.jdFrac();

    double dtr = iauDtdb(tt1, tt2, 0.0, 0.0, 0.0, 0.0);

    double tdb1 = 0.0;
    double tdb2 = 0.0;

    int status = iauTttdb(tt1, tt2, dtr, &tdb1, &tdb2);
    if (status != 0) throw std::invalid_argument("TT to TDB conversion failed");

    return Time<Scale::TDB>(tdb1, tdb2);
}