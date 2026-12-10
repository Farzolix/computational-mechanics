#include "time/eop/EopProvider.hpp"
#include "time/taiMinusUtc.hpp"
#include "time/TimeConverter.hpp"

#include <cassert>
#include <cmath>
#include <numbers>
#include <iostream>
#include <stdexcept>

int main() {

    EopProvider provider(
        "data/eopc04_20u24.1962-now.txt"
    );

    constexpr double ARCSEC_TO_RAD =
        std::numbers::pi / 648000.0;

    // 1. Exact date

    auto eop = provider.get(37665.0);

    assert(eop.mjd == 37665.0);
    assert(std::abs(eop.dut1 - 0.0326338) < 1e-10);
    assert(std::abs(eop.lod - 0.0017230) < 1e-10);

    std::cout << "[OK] Exact date\n";


    // 2. Angular units

    assert(std::abs(
        eop.xp - (-0.012700 * ARCSEC_TO_RAD)
    ) < 1e-12);

    assert(std::abs(
        eop.yp - (0.213000 * ARCSEC_TO_RAD)
    ) < 1e-12);

    std::cout << "[OK] Angular units\n";


    // 3. Linear interpolation

    auto middle = provider.get(37666.5);

    assert(middle.mjd == 37666.5);

    assert(std::abs(
        middle.dut1 - 0.03180365
    ) < 1e-10);

    assert(std::abs(
        middle.xp - (-0.01745 * ARCSEC_TO_RAD)
    ) < 1e-12);

    std::cout << "[OK] Linear interpolation\n";


    // 4. Invalid date

    bool exceptionCaught = false;

    try {
        provider.get(30000.0);
    }
    catch (const std::out_of_range&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    std::cout << "[OK] Invalid date\n";


    // 5. TAI - UTC at leap second boundary

    assert(std::abs(
        taiMinusUtc(57753.0) - 36.0
    ) < 1e-10);

    assert(std::abs(
        taiMinusUtc(57754.0) - 37.0
    ) < 1e-10);

    std::cout << "[OK] TAI-UTC\n";


    // 6. DUT1 interpolation across leap second

    auto before = provider.get(57753.0);
    auto after = provider.get(57754.0);
    auto interpolated = provider.get(57753.5);

    double expectedDut1 =
        (before.dut1 + after.dut1 - 1.0) / 2.0;

    assert(std::abs(
        interpolated.dut1 - expectedDut1
    ) < 1e-10);

    std::cout << "[OK] Leap second interpolation\n";


    // 7. Integration with TimeConverter

    auto utc = Time<Scale::UTC>::fromCalendar(
        2025, 1, 1, 12, 0, 0.0
    );

    auto parameters = provider.get(utc.mjd());

    TimeConverter converter;

    auto ut1 = converter.convert<Scale::UT1>(
        utc, parameters.dut1
    );

    auto restored = converter.convert<Scale::UTC>(
        ut1, parameters.dut1
    );

    assert(std::abs(restored - utc) < 1e-6);

    std::cout << "[OK] TimeConverter integration\n";

    std::cout << "\nAll EOP tests passed.\n";

    return 0;
}