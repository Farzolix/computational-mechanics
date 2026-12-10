#pragma once
#include <vector>
#include <string>
#include "time/eop/EopData.hpp"

class EopProvider { 
    std::vector<EOP> data_;

public:
    explicit EopProvider(const std::string& filename);
    EOP get(double mjd) const;
};