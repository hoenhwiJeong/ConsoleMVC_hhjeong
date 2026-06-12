#include "SampleController.h"
#include "../view/SampleView.h"
#include "../view/MainView.h"
#include <algorithm>

void SampleController::run() {
    while (true) {
        int choice = SampleView::showMenu();
        switch (choice) {
        case 1: {
            Sample s = SampleView::inputNewSample();
            if (addSample(s))
                MainView::showMessage("시료가 등록되었습니다.");
            else
                MainView::showError("이미 존재하는 시료 ID입니다.");
            break;
        }
        case 2:
            SampleView::showSampleList(samples_);
            break;
        case 3: {
            auto kw = SampleView::inputSearchKeyword();
            auto results = searchSamples(kw);
            if (results.empty())
                SampleView::showNotFound();
            else
                SampleView::showSampleList(results);
            break;
        }
        case 0:
            return;
        default:
            MainView::showError("잘못된 입력입니다.");
        }
        MainView::pause();
    }
}

bool SampleController::addSample(const Sample& sample) {
    for (const auto& s : samples_)
        if (s.id == sample.id) return false;
    samples_.push_back(sample);
    return true;
}

std::vector<Sample> SampleController::getAllSamples() const {
    return samples_;
}

std::vector<Sample> SampleController::searchSamples(const std::string& keyword) const {
    std::vector<Sample> result;
    for (const auto& s : samples_)
        if (s.id.find(keyword)   != std::string::npos ||
            s.name.find(keyword) != std::string::npos)
            result.push_back(s);
    return result;
}

bool SampleController::updateStock(const std::string& id, int delta) {
    for (auto& s : samples_) {
        if (s.id == id) {
            s.stock += delta;
            return true;
        }
    }
    return false;
}

const Sample* SampleController::findById(const std::string& id) const {
    for (const auto& s : samples_)
        if (s.id == id) return &s;
    return nullptr;
}
