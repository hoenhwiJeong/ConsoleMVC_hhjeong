#pragma once
#include <vector>
#include <string>
#include "../model/Sample.h"

class SampleController {
public:
    void run();

    bool              addSample(const Sample& sample);
    std::vector<Sample> getAllSamples() const;
    std::vector<Sample> searchSamples(const std::string& keyword) const;
    bool              updateStock(const std::string& id, int delta);
    const Sample*     findById(const std::string& id) const;

private:
    std::vector<Sample> samples_;
};
