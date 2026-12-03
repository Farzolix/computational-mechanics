#include "time/scaleToString.hpp"
#include <stdexcept>

const char* scaleToString(Scale scale){
    switch (scale)
    {
    case Scale::TAI:
        return "TAI";

    case Scale::TT:
        return "TT";
    
    case Scale::UTC:
        return "UTC";

    case Scale::UT1:
        return "UT1";
    
    case Scale::TCB:
        return "TCB";

    case Scale::TCG:
        return "TCG";

    case Scale::TDB:
        return "TDB";
    }

    throw std::invalid_argument("Invalid time scale");
}