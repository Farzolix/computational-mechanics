#include <cmath>
#include "time/Time.hpp"

#include "time/scaleToString.hpp"
#include <stdexcept>

extern "C" {
    #include "sofa.h"
}

template<Scale S>
Time<S>::Time(double jd1, double jd2) noexcept {

    double jd1Int = std::floor(jd1);
    double jd1Frac = jd1 - jd1Int;
    double jd2Int = std::floor(jd2);
    double jd2Frac = jd2 - jd2Int;

    double fracSum = std::floor(jd1Frac + jd2Frac);

    jdInt_ = jd1Int + jd2Int + fracSum;
    jdFrac_ = jd1Frac + jd2Frac - fracSum;
}

template<Scale S>
double Time<S>::jdInt() const noexcept {
    return jdInt_;
}

template<Scale S>
double Time<S>::jdFrac() const noexcept {
    return jdFrac_;
}

template<Scale S>
double Time<S>::jd() const noexcept {
    return jdInt_ + jdFrac_;
}

template<Scale S>
double Time<S>::mjd() const noexcept {
    return (jdInt_ - 2400000.0) + (jdFrac_ - 0.5);
}

template<Scale S>
Time<S> Time<S>::fromJD(double jd) noexcept {
    return Time(jd, 0.0);
}

template<Scale S>
Time<S> Time<S>::fromMJD(double mjd) noexcept {
    return Time(mjd, 2400000.5);
}

template<Scale S>
Time<S> Time<S>::fromCalendar(int year, int month, int day, int hour, int minute, double seconds){
    const char* scale = scaleToString(S);
    double d1 = 0.0;
    double d2 = 0.0;
    int status = iauDtf2d(scale,
                        year, month, day, hour, minute, seconds, 
                        &d1, &d2);
    if (status != 0) throw std::invalid_argument("Invalid calendar date or SOFA warning");
    return Time<S>(d1, d2);
}



template class Time<Scale::TT>;
template class Time<Scale::TAI>;
template class Time<Scale::UTC>;
template class Time<Scale::UT1>;
template class Time<Scale::TCG>;
template class Time<Scale::TDB>;
template class Time<Scale::TCB>;
