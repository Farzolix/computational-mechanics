#include "time/conversions/tcgToTt.hpp"
#include <stdexcept>
extern "C" {
    #include "sofa.h"
}

Time<Scale::TT> tcgToTt(const Time<Scale::TCG>& tcg){

    double tcg1 = tcg.jdInt();
    double tcg2 = tcg.jdFrac();
    double tt1 = 0.0;
    double tt2 = 0.0; 

    int status = iauTcgtt(tcg1, tcg2, &tt1, &tt2);
    if (status != 0) throw std::invalid_argument("TCG to TT conversion failed");

    return Time<Scale::TT>(tt1, tt2);
}