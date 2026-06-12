#include "SampleView.h"
#include <iostream>
#include <iomanip>
#include <limits>

int SampleView::showMenu() {
    std::cout << "\n--- 시료 관리 ---\n";
    std::cout << "  1. 시료 등록\n";
    std::cout << "  2. 시료 목록 조회\n";
    std::cout << "  3. 시료 검색\n";
    std::cout << "  0. 뒤로\n";
    std::cout << "선택: ";
    int choice = 0;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return choice;
}

Sample SampleView::inputNewSample() {
    Sample s;
    std::cout << "시료 ID (예: S-006): ";
    std::getline(std::cin, s.id);
    std::cout << "시료 이름: ";
    std::getline(std::cin, s.name);
    std::cout << "평균 생산시간 (min/ea): ";
    std::cin >> s.avgProductionTime;
    std::cout << "수율 (예: 0.92): ";
    std::cin >> s.yieldRate;
    std::cout << "초기 재고 수량: ";
    std::cin >> s.stock;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return s;
}

std::string SampleView::inputSearchKeyword() {
    std::cout << "검색어: ";
    std::string kw;
    std::getline(std::cin, kw);
    return kw;
}

void SampleView::showSampleList(const std::vector<Sample>& samples) {
    if (samples.empty()) {
        std::cout << "등록된 시료가 없습니다.\n";
        return;
    }
    std::cout << "\n" << std::string(72, '-') << "\n";
    std::cout << std::left
              << std::setw(8)  << "ID"
              << std::setw(24) << "이름"
              << std::setw(12) << "생산시간"
              << std::setw(10) << "수율"
              << std::setw(10) << "재고"
              << "\n";
    std::cout << std::string(72, '-') << "\n";
    for (const auto& s : samples) {
        std::cout << std::left
                  << std::setw(8)  << s.id
                  << std::setw(24) << s.name
                  << std::setw(12) << (std::to_string(s.avgProductionTime) + " min")
                  << std::setw(10) << s.yieldRate
                  << std::setw(10) << (std::to_string(s.stock) + " ea")
                  << "\n";
    }
    std::cout << std::string(72, '-') << "\n";
    std::cout << "총 " << samples.size() << "개\n";
}

void SampleView::showSampleDetail(const Sample& s) {
    std::cout << "\n[시료 상세]\n";
    std::cout << "  ID       : " << s.id << "\n";
    std::cout << "  이름     : " << s.name << "\n";
    std::cout << "  생산시간 : " << s.avgProductionTime << " min/ea\n";
    std::cout << "  수율     : " << s.yieldRate << "\n";
    std::cout << "  재고     : " << s.stock << " ea\n";
}

void SampleView::showNotFound() {
    std::cout << "검색 결과가 없습니다.\n";
}
