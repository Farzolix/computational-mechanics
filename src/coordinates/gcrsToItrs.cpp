#include "coordinates/gcrsToItrs.hpp"
#include "time/TimeConverter.hpp"

#include <cmath>

extern "C" {
    #include "sofa.h"
}

Transformation gcrsToItrs(const Time<Scale::UTC>& utc,const EopProvider& provider) {

    EOP eop = provider.get(utc.mjd());
    TimeConverter converter;

    auto tt = converter.convert<Scale::TT>(utc, eop.dut1);
    auto ut1 = converter.convert<Scale::UT1>(utc, eop.dut1);

    double x, y, s;
    iauXys06a(tt.jdInt(), tt.jdFrac(), &x, &y, &s);

    x += eop.dx;
    y += eop.dy;

    s = iauS06(tt.jdInt(), tt.jdFrac(), x, y);

    //GCRS -> CIRS

    double rc2i[3][3];
    iauC2ixys(x, y, s, rc2i);

    //Earth rotation angle
    double era = iauEra00(ut1.jdInt(), ut1.jdFrac());


    double sp = iauSp00(tt.jdInt(), tt.jdFrac());
    double rpom[3][3];
    iauPom00(eop.xp, eop.yp, sp, rpom);

    Eigen::Matrix3d C;
    Eigen::Matrix3d W;

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            C(i, j) = rc2i[i][j];
            W(i, j) = rpom[i][j];
        }
    }
    //Earth rotation matrix

    double c = std::cos(era);
    double sn = std::sin(era);
    Eigen::Matrix3d R;
    R <<  c, sn, 0,
         -sn, c, 0,
           0, 0, 1;

    //Rotation matrix derivative

    constexpr double omega0 = 7.29211514670698e-5;
    double omega = omega0 * (1.0 - eop.lod / 86400.0);
    Eigen::Matrix3d dR;
    dR << -sn,  c, 0,
           -c, -sn, 0,
            0,   0, 0;
    dR *= omega;

    //Final transformation
    Eigen::Matrix3d Q = W * R * C;
    Eigen::Matrix3d dQ = W * dR * C;
    return Transformation(
        Q,
        dQ,
        Eigen::Vector3d::Zero(),
        Eigen::Vector3d::Zero()
    );
}