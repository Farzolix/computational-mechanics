#pragma once
#include "time/Time.hpp"

Time<Scale::TDB> ttToTdb(const Time<Scale::TT>& tt, double elong, double u, double v, double dut); //топоцентрическая
//elong - восточная долгота наблюдателя, рад
//u - расстояние до оси вращения Землиб км
//v - расстояни к северу от плоскости экватораб км

Time<Scale::TDB> ttToTdb(const Time<Scale::TT>& tt); //геоцентрический