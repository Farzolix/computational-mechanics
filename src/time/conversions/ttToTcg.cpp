#include "time/conversions/ttToTcg.hpp"
#include <stdexcept>
extern "C"{
    #include "sofa.h"
}

Time<Scale::TCG> ttToTcg(const Time<Scale::TT>& tt){

    double tt1 = tt.jdInt();
    double tt2 = tt.jdFrac();
    double tcg1 = 0.0;
    double tcg2 = 0.0;

    int status = iauTttcg(tt1, tt2, &tcg1, &tcg2);
    if (status != 0) throw std::invalid_argument("TT to TCG conversion failed");

    return Time<Scale::TCG>(tcg1, tcg2);
} 