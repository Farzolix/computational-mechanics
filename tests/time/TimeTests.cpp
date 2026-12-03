#include "time/Time.hpp"
#include "time/scaleToString.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <type_traits>

using TimeTT = Time<Scale::TT>;
using TimeUTC = Time<Scale::UTC>;
using TimeTAI = Time<Scale::TAI>;


// Type safety

template<typename T1, typename T2>
concept Subtractable = requires(T1 a, T2 b) {
    a - b;
};

static_assert(Subtractable<TimeTT, TimeTT>);
static_assert(Subtractable<TimeTAI, TimeTAI>);

static_assert(!Subtractable<TimeTT, TimeUTC>);
static_assert(!Subtractable<TimeTAI, TimeTT>);

static_assert(!std::is_assignable_v<TimeTT&, TimeUTC>);


// Calendar conversion for different scales

template<Scale S>
void testCalendar() {
    auto time = Time<S>::fromCalendar(
        2000, 1, 1, 12, 0, 0.0
    );

    assert(time.jdInt() == 2451545.0);
    assert(std::abs(time.jdFrac()) < 1e-12);
    assert(std::abs(time.mjd() - 51544.5) < 1e-9);
}


int main() {

    // 1. Julian date normalization

    TimeTT a1(2460000.7, 0.6);
    TimeTT b1(2460001.2, -0.5);
    TimeTT c1(2460000.9, 0.3);
    TimeTT d1(2460000.1, -0.3);

    assert(a1.jdInt() == 2460001);
    assert(std::abs(a1.jdFrac() - 0.3) < 1e-9);

    assert(b1.jdInt() == 2460000);
    assert(std::abs(b1.jdFrac() - 0.7) < 1e-9);

    assert(c1.jdInt() == 2460001);
    assert(std::abs(c1.jdFrac() - 0.2) < 1e-9);

    assert(d1.jdInt() == 2459999);
    assert(std::abs(d1.jdFrac() - 0.8) < 1e-9);

    std::cout << "[OK] JD normalization\n";


    // 2. JD and MJD conversions

    TimeTT e1 = TimeTT::fromJD(2460000.7);
    TimeTT e2 = TimeTT::fromMJD(60000.2);

    assert(std::abs(e1.jd() - 2460000.7) < 1e-9);
    assert(std::abs(e1.mjd() - 60000.2) < 1e-9);

    assert(std::abs(e2.jd() - 2460000.7) < 1e-9);
    assert(std::abs(e2.mjd() - 60000.2) < 1e-9);

    std::cout << "[OK] JD and MJD conversions\n";


    // 3. Time difference

    TimeTT first(2460001.5);
    TimeTT second(2460001.0);

    assert(std::abs((first - second) - 43200.0) < 1e-6);
    assert(std::abs((second - first) + 43200.0) < 1e-6);

    std::cout << "[OK] Time difference\n";


    // 4. Time arithmetic

    TimeTT base(2460000.5);

    TimeTT plus = base + 3600.0;
    TimeTT minus = base - 3600.0;

    assert(std::abs((plus - base) - 3600.0) < 1e-6);
    assert(std::abs((base - minus) - 3600.0) < 1e-6);

    assert(std::abs((base - plus) + 3600.0) < 1e-6);
    assert(std::abs((minus - base) + 3600.0) < 1e-6);

    // Crossing a Julian day boundary

    TimeTT boundary(2460000.0, 0.99);
    TimeTT next = boundary + 3600.0;

    assert(next.jdInt() == 2460001.0);
    assert(next.jdFrac() >= 0.0);
    assert(next.jdFrac() < 1.0);
    assert(std::abs((next - boundary) - 3600.0) < 1e-6);

    std::cout << "[OK] Time arithmetic\n";


    // 5. Comparison operators

    TimeTT cmp1(2460000.5);
    TimeTT cmp2(2460001.0);
    TimeTT cmp3(2460000.5);

    assert(cmp1 < cmp2);
    assert(cmp2 > cmp1);
    assert(cmp1 <= cmp3);
    assert(cmp1 >= cmp3);
    assert(cmp1 == cmp3);
    assert(cmp1 != cmp2);

    std::cout << "[OK] Comparison operators\n";


    // 6. Numerical precision

    TimeTT preciseBase(2460000.0, 0.25);

    double microsecond = 1e-6;

    TimeTT preciseNext = preciseBase + microsecond;

    assert(preciseNext > preciseBase);

    assert(
        std::abs((preciseNext - preciseBase) - microsecond)
        < 1e-9
    );

    std::cout << "[OK] Numerical precision\n";


    // 7. Calendar conversions

    testCalendar<Scale::UTC>();
    testCalendar<Scale::TAI>();
    testCalendar<Scale::TT>();
    testCalendar<Scale::UT1>();
    testCalendar<Scale::TCG>();
    testCalendar<Scale::TCB>();
    testCalendar<Scale::TDB>();

    std::cout << "[OK] Calendar conversions\n";


    // 8. UTC leap second

    auto beforeLeap = TimeUTC::fromCalendar(
        2016, 12, 31, 23, 59, 59.0
    );

    auto leapSecond = TimeUTC::fromCalendar(
        2016, 12, 31, 23, 59, 60.0
    );

    auto afterLeap = TimeUTC::fromCalendar(
        2017, 1, 1, 0, 0, 0.0
    );

    assert(beforeLeap < leapSecond);
    assert(leapSecond < afterLeap);

    std::cout << "[OK] UTC leap second representation\n";


    // 9. Scale names

    assert(std::string_view(scaleToString(Scale::UTC)) == "UTC");
    assert(std::string_view(scaleToString(Scale::TAI)) == "TAI");
    assert(std::string_view(scaleToString(Scale::TT))  == "TT");
    assert(std::string_view(scaleToString(Scale::UT1)) == "UT1");
    assert(std::string_view(scaleToString(Scale::TCG)) == "TCG");
    assert(std::string_view(scaleToString(Scale::TCB)) == "TCB");
    assert(std::string_view(scaleToString(Scale::TDB)) == "TDB");

    std::cout << "[OK] Scale names\n";


    // 10. Invalid calendar date

    bool invalidDateCaught = false;

    try {
        TimeTT::fromCalendar(2000, 13, 1, 12, 0, 0.0);
    }
    catch (const std::invalid_argument&) {
        invalidDateCaught = true;
    }

    assert(invalidDateCaught);

    std::cout << "[OK] Invalid calendar date handling\n";


    // 11. Invalid time scale

    bool invalidScaleCaught = false;

    try {
        scaleToString(static_cast<Scale>(100));
    }
    catch (const std::invalid_argument&) {
        invalidScaleCaught = true;
    }

    assert(invalidScaleCaught);

    std::cout << "[OK] Invalid time scale handling\n";


    std::cout << "\nAll Time tests passed successfully.\n";

    return 0;
}