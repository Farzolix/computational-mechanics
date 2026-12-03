#pragma once
#include <compare>
#include "time/Scale.hpp"

template<Scale S>
class Time {
    double jdInt_;
    double jdFrac_;
public:
    Time(double jd1 = 0, double jd2 = 0) noexcept;

    double jdInt() const noexcept;
    double jdFrac() const noexcept;
    double jd() const noexcept;
    double mjd() const noexcept;
    
    static Time fromJD(double jd) noexcept;
    static Time fromMJD(double mjd) noexcept;

    static Time fromCalendar(int year, int month, int day, int hour, int minute, double seconds);



    auto operator<=>(const Time& other) const noexcept = default;
};


template<Scale S>
double operator-(const Time<S>& first, const Time<S>& second) noexcept;

template<Scale S>
Time<S> operator-(const Time<S>& time, double secs) noexcept;
template<Scale S>
Time<S> operator+(const Time<S>& time, double secs) noexcept;


template<Scale S>
double operator-(const Time<S>& first, const Time<S>& second) noexcept {
    double delta;
    delta = (first.jdInt() - second.jdInt()) + (first.jdFrac() - second.jdFrac());
    return delta * 24 * 3600;
}

template<Scale S>
Time<S> operator-(const Time<S>& time, double secs) noexcept {
    double jdInt = time.jdInt();
    double jdFrac = time.jdFrac();
    double days = secs / (24 * 3600);
    return Time<S>(jdInt, jdFrac - days);
}

template<Scale S>
Time<S> operator+(const Time<S>& time, double secs) noexcept {
    double jdInt = time.jdInt();
    double jdFrac = time.jdFrac();
    double days = secs / (24 * 3600);
    return Time<S>(jdInt, jdFrac + days);
}