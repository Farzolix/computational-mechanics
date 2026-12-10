#pragma once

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

class TimeConverter {
public:

    template<Scale To, Scale From>
    Time<To> convert(const Time<From>& time, double dut1) {

        if constexpr (From == To) {
            return time;
        }
        else {
            auto tai = toTai(time, dut1);
            return fromTai<To>(tai, dut1);
        }
    }

private:

    template<Scale From>
    Time<Scale::TAI> toTai(const Time<From>& time, double dut1) {

        if constexpr (From == Scale::TAI) {
            return time;
        }
        else if constexpr (From == Scale::TT) {
            return ttToTai(time);
        }
        else if constexpr (From == Scale::TCG) {
            return ttToTai(tcgToTt(time));
        }
        else if constexpr (From == Scale::TDB) {
            return ttToTai(tdbToTt(time));
        }
        else if constexpr (From == Scale::TCB) {
            return ttToTai(tdbToTt(tcbToTdb(time)));
        }
        else if constexpr (From == Scale::UTC) {
            return utcToTai(time);
        }
        else if constexpr (From == Scale::UT1) {
            return utcToTai(ut1ToUtc(time, dut1));
        }
    }

    template<Scale To>
    Time<To> fromTai(const Time<Scale::TAI>& tai, double dut1) {

        if constexpr (To == Scale::TAI) {
            return tai;
        }
        else if constexpr (To == Scale::TT) {
            return taiToTt(tai);
        }
        else if constexpr (To == Scale::TCG) {
            return ttToTcg(taiToTt(tai));
        }
        else if constexpr (To == Scale::TDB) {
            return ttToTdb(taiToTt(tai));
        }
        else if constexpr (To == Scale::TCB) {
            return tdbToTcb(ttToTdb(taiToTt(tai)));
        }
        else if constexpr (To == Scale::UTC) {
            return taiToUtc(tai);
        }
        else if constexpr (To == Scale::UT1) {
            return utcToUt1(taiToUtc(tai), dut1);
        }
    }
};