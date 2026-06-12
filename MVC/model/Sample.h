#pragma once
#include <string>

struct Sample {
    std::string id;
    std::string name;
    double      avgProductionTime = 0.0;
    double      yieldRate         = 0.0;
    int         stock             = 0;
};
