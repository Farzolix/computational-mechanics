#include "time/eop/EopProvider.hpp"
#include "time/taiMinusUtc.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <numbers>
#include <algorithm>
#include <cmath>

EopProvider::EopProvider(const std::string& filename) {

    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open EOP file: " + filename);
    }

    constexpr double ARCSEC_TO_RAD = std::numbers::pi / 648000.0;
    std::string line;
    while (std::getline(file, line)) {

        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::istringstream iss(line);

        int year, month, day, hour;
        double xrt, yrt;
        EOP eop{};

        if (!(iss >> year >> month >> day >> hour
                  >> eop.mjd
                  >> eop.xp >> eop.yp
                  >> eop.dut1
                  >> eop.dx >> eop.dy
                  >> xrt >> yrt
                  >> eop.lod)) {
            throw std::runtime_error("Invalid EOP record: " + line);
        }

        eop.xp *= ARCSEC_TO_RAD;
        eop.yp *= ARCSEC_TO_RAD;
        eop.dx *= ARCSEC_TO_RAD;
        eop.dy *= ARCSEC_TO_RAD;

        if (!data_.empty() && eop.mjd <= data_.back().mjd) {
            throw std::runtime_error("EOP dates are not strictly increasing");
        }
        data_.push_back(eop);
    }

    if (file.bad()) {
        throw std::runtime_error("Error reading EOP file");
    }
    if (data_.empty()) {
        throw std::runtime_error("EOP file contains no data");
    }
}

EOP EopProvider::get(double mjd) const {
    if (mjd < data_.front().mjd || mjd > data_.back().mjd || !std::isfinite(mjd)) {
        throw std::out_of_range("MJD is outside EOP data range");
    }
    //бинпоиск
    auto it = std::lower_bound(data_.begin(), data_.end(), mjd, [](const EOP& eop, double value) {
        return eop.mjd < value;
    });
    if (it->mjd == mjd){
        return *it;
    }
    //Если точного значения нет интерполируем
    const EOP& left = *(it - 1);
    const EOP& right = *it;

    double alpha = (mjd - left.mjd) / (right.mjd - left.mjd);
    EOP result{};
    result.mjd = mjd;
    result.xp = std::lerp(left.xp, right.xp, alpha);
    result.yp = std::lerp(left.yp, right.yp, alpha);
    result.dx = std::lerp(left.dx, right.dx, alpha);
    result.dy = std::lerp(left.dy, right.dy, alpha);
    result.lod = std::lerp(left.lod, right.lod, alpha);

    //для дута будем интерполировать ut1 - tai которое не испытыает скачков высокосной секнды 
    double leftUt1Tai = left.dut1 - taiMinusUtc(left.mjd);
    double rightUt1Tai = right.dut1 - taiMinusUtc(right.mjd);

    double ut1Tai = std::lerp(leftUt1Tai, rightUt1Tai, alpha);
    result.dut1 = ut1Tai + taiMinusUtc(mjd);

    return result;

}