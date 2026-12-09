#include "time/conversions/tcbToTdb.hpp"
#include <stdexcept>
extern "C" {
    #include "sofa.h"
}

Time<Scale::TDB> tcbToTdb(const Time<Scale::TCB>& tcb){

    double tcb1 = tcb.jdInt();
    double tcb2 = tcb.jdFrac();
    double tdb1 = 0.0;
    double tdb2 = 0.0;

    int status = iauTcbtdb(tcb1, tcb2, &tdb1, &tdb2);
    if (status != 0) throw std::invalid_argument("TCB to TDB conversion failed");

    return Time<Scale::TDB>(tdb1, tdb2);
}