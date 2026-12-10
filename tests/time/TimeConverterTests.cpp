#include "time/TimeConverter.hpp"
#include "time/scaleToString.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <iomanip>

constexpr double EPS = 1e-6;
constexpr double DUT1 = -0.15;

template<Scale To, Scale From>
void checkConversion(
    TimeConverter& converter,
    const Time<From>& source,
    const Time<To>& expected
) {
    const auto result = converter.convert<To>(source, DUT1);

    const double error = std::abs(result - expected);

    if (!(error <= EPS)) {
        std::cerr << std::setprecision(16)
                  << "[FAIL] "
                  << scaleToString(From)
                  << " -> "
                  << scaleToString(To)
                  << "\nError: " << error << " s\n";

        std::exit(EXIT_FAILURE);
    }

    std::cout << "[OK] "
              << scaleToString(From)
              << " -> "
              << scaleToString(To)
              << "\n";
}


template<Scale From>
void checkAll(
    TimeConverter& converter,
    const Time<From>& source,
    const Time<Scale::UTC>& utc,
    const Time<Scale::TAI>& tai,
    const Time<Scale::TT>& tt,
    const Time<Scale::UT1>& ut1,
    const Time<Scale::TCG>& tcg,
    const Time<Scale::TDB>& tdb,
    const Time<Scale::TCB>& tcb
) {
    checkConversion(converter, source, utc);
    checkConversion(converter, source, tai);
    checkConversion(converter, source, tt);
    checkConversion(converter, source, ut1);
    checkConversion(converter, source, tcg);
    checkConversion(converter, source, tdb);
    checkConversion(converter, source, tcb);
}


int main() {

    TimeConverter converter;

    // Reference values

    const auto utc = Time<Scale::UTC>::fromCalendar(
        2025, 1, 1, 12, 0, 0.0
    );

    const auto tai = utcToTai(utc);
    const auto tt = taiToTt(tai);
    const auto ut1 = utcToUt1(utc, DUT1);
    const auto tcg = ttToTcg(tt);
    const auto tdb = ttToTdb(tt);
    const auto tcb = tdbToTcb(tdb);


    // Check all 49 combinations

    checkAll(converter, utc, utc, tai, tt, ut1, tcg, tdb, tcb);
    checkAll(converter, tai, utc, tai, tt, ut1, tcg, tdb, tcb);
    checkAll(converter, tt,  utc, tai, tt, ut1, tcg, tdb, tcb);
    checkAll(converter, ut1, utc, tai, tt, ut1, tcg, tdb, tcb);
    checkAll(converter, tcg, utc, tai, tt, ut1, tcg, tdb, tcb);
    checkAll(converter, tdb, utc, tai, tt, ut1, tcg, tdb, tcb);
    checkAll(converter, tcb, utc, tai, tt, ut1, tcg, tdb, tcb);


    std::cout << "\nAll 49 TimeConverter tests passed.\n";

    return 0;
}