#include "time/conversions/tdbToTcb.hpp"
#include <stdexcept>
extern "C" {
    #include "sofa.h"
}

Time<Scale::TCB> tdbToTcb(const Time<Scale::TDB>& tdb){

    double tdb1 = tdb.jdInt();
    double tdb2 = tdb.jdFrac();
    double tcb1 = 0.0;
    double tcb2 = 0.0;

    int status = iauTdbtcb(tdb1, tdb2, &tcb1, &tcb2);
    if (status != 0) throw std::invalid_argument("TDB to TCB conversion failed");

    return Time<Scale::TCB>(tcb1, tcb2);
}