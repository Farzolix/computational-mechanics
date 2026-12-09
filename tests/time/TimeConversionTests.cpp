#include "time/Time.hpp"

#include "time/conversions/taiToTt.hpp"
#include "time/conversions/ttToTai.hpp"
#include "time/conversions/taiToUtc.hpp"
#include "time/conversions/utcToTai.hpp"
#include "time/conversions/ttToTcg.hpp"
#include "time/conversions/tcgToTt.hpp"
#include "time/conversions/tdbToTcb.hpp"
#include "time/conversions/tcbToTdb.hpp"
#include "time/conversions/utcToUt1.hpp"
#include "time/conversions/ut1ToUtc.hpp"
#include "time/conversions/ttToTdb.hpp"
#include "time/conversions/tdbToTt.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <iomanip>

extern "C" {
    #include "sofa.h"
}

constexpr double SECONDS_PER_DAY = 86400.0;
constexpr double EPS = 1e-6;

// Numerical difference between two JD representations
template<Scale S1, Scale S2>
double offsetSeconds(const Time<S1>& first,
                     const Time<S2>& second) {

    return ((first.jdInt() - second.jdInt())
          + (first.jdFrac() - second.jdFrac()))
          * SECONDS_PER_DAY;
}

// Test helper
void checkNear(const char* name,
               double actual,
               double expected,
               double eps = EPS) {

    if (!(std::abs(actual - expected) <= eps)) {
        std::cerr << std::setprecision(16)
                  << "[FAIL] " << name
                  << "\nExpected: " << expected
                  << "\nActual:   " << actual
                  << "\n";
        std::exit(EXIT_FAILURE);
    }

    std::cout << "[OK] " << name << "\n";
}

int main() {

    const auto utc = Time<Scale::UTC>::fromCalendar(
        2025, 1, 1, 12, 0, 0.0
    );

    // 1. UTC <-> TAI

    const auto tai = utcToTai(utc);

    checkNear("UTC -> TAI",
              offsetSeconds(tai, utc), 37.0);

    checkNear("UTC -> TAI -> UTC",
              offsetSeconds(taiToUtc(tai), utc), 0.0);


    // 2. TAI <-> TT

    const auto tt = taiToTt(tai);

    checkNear("TAI -> TT",
              offsetSeconds(tt, tai), 32.184);

    checkNear("TAI -> TT -> TAI",
              offsetSeconds(ttToTai(tt), tai), 0.0);

    checkNear("UTC -> TAI -> TT",
              offsetSeconds(tt, utc), 69.184);


    // 3. TT <-> TCG

    constexpr double LG = 6.969290134e-10;

    const auto tcg = ttToTcg(tt);

    const double ttElapsed =
        ((tt.jdInt() - 2443144.5)
        + tt.jdFrac()) * SECONDS_PER_DAY - 32.184;

    const double expectedTcgOffset =
        LG / (1.0 - LG) * ttElapsed;

    checkNear("TT -> TCG",
              offsetSeconds(tcg, tt),
              expectedTcgOffset);

    checkNear("TT -> TCG -> TT",
              offsetSeconds(tcgToTt(tcg), tt), 0.0);


    // 4. UTC <-> UT1

    constexpr double dut1 = -0.15;

    const auto ut1 = utcToUt1(utc, dut1);

    checkNear("UTC -> UT1",
              offsetSeconds(ut1, utc), dut1);

    checkNear("UTC -> UT1 -> UTC",
              offsetSeconds(ut1ToUtc(ut1, dut1), utc),
              0.0);


    // 5. TT <-> TDB (geocentric)

    const auto tdb = ttToTdb(tt);

    const double expectedDtr = iauDtdb(
        tt.jdInt(), tt.jdFrac(),
        0.0, 0.0, 0.0, 0.0
    );

    checkNear("TT -> TDB",
              offsetSeconds(tdb, tt), expectedDtr);

    checkNear("TT -> TDB -> TT",
              offsetSeconds(tdbToTt(tdb), tt), 0.0);


    // 6. TDB <-> TCB

    constexpr double LB = 1.550519768e-8;
    constexpr double TDB0 = -65.5e-6;

    const auto tcb = tdbToTcb(tdb);

    const double tdbElapsed =
        ((tdb.jdInt() - 2443144.5)
        + tdb.jdFrac()) * SECONDS_PER_DAY - 32.184;

    const double expectedTcbOffset =
        (LB * tdbElapsed - TDB0) / (1.0 - LB);

    checkNear("TDB -> TCB",
              offsetSeconds(tcb, tdb),
              expectedTcbOffset);

    checkNear("TDB -> TCB -> TDB",
              offsetSeconds(tcbToTdb(tcb), tdb), 0.0);


    // 7. Topocentric TT -> TDB

    constexpr double elong = 0.7;
    constexpr double u = 5000.0;
    constexpr double v = 3500.0;

    const auto tdbTopo = ttToTdb(
        tt, elong, u, v, dut1
    );

    const double ut =
        0.5 + dut1 / SECONDS_PER_DAY;

    const double expectedTopoDtr = iauDtdb(
        tt.jdInt(), tt.jdFrac(),
        ut, elong, u, v
    );

    checkNear("TT -> TDB topocentric",
              offsetSeconds(tdbTopo, tt),
              expectedTopoDtr, 1e-9);


    // 8. Complete conversion chain

    const auto restoredUtc = taiToUtc(
        ttToTai(
            tdbToTt(
                tcbToTdb(tcb)
            )
        )
    );

    checkNear("UTC -> TCB -> UTC",
              offsetSeconds(restoredUtc, utc), 0.0);


    // 9. UTC leap second

    const auto beforeLeap =
        Time<Scale::UTC>::fromCalendar(
            2016, 12, 31, 23, 59, 59.0
        );

    const auto leap =
        Time<Scale::UTC>::fromCalendar(
            2016, 12, 31, 23, 59, 60.0
        );

    const auto afterLeap =
        Time<Scale::UTC>::fromCalendar(
            2017, 1, 1, 0, 0, 0.0
        );

    checkNear("Leap second: first interval",
              offsetSeconds(
                  utcToTai(leap),
                  utcToTai(beforeLeap)
              ), 1.0);

    checkNear("Leap second: second interval",
              offsetSeconds(
                  utcToTai(afterLeap),
                  utcToTai(leap)
              ), 1.0);

    std::cout << "\nAll TimeConversion tests passed.\n";

    return 0;
}