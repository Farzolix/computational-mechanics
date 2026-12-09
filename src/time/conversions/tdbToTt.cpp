#include "time/conversions/tdbToTt.hpp"
#include <stdexcept>
extern "C" {
    #include "sofa.h"
}

Time<Scale::TT> tdbToTt(const Time<Scale::TDB>& tdb){

    double tdb1 = tdb.jdInt();
    double tdb2 = tdb.jdFrac();


    double dtr = iauDtdb(tdb1, tdb2, 0.0, 0.0, 0.0, 0.0);

    double tt1 = 0.0;
    double tt2 = 0.0;

    int status = iauTdbtt(tdb1 , tdb2, dtr, &tt1, &tt2);
    if (status != 0) throw std::invalid_argument("TDB to TT conversion failed");

    return Time<Scale::TT>(tt1, tt2);
}