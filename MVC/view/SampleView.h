#pragma once
#include <string>
#include <vector>
#include "../model/Sample.h"

class SampleView {
public:
    static int         showMenu();
    static Sample      inputNewSample();
    static std::string inputSearchKeyword();
    static void        showSampleList(const std::vector<Sample>& samples);
    static void        showSampleDetail(const Sample& sample);
    static void        showNotFound();
};
