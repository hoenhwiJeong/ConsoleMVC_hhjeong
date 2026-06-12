#include "MainView.h"
#include <iostream>
#include <limits>

int MainView::showMainMenu() {
    std::cout << "\n========================================\n";
    std::cout << "     S-Semi 시료 생산주문관리 시스템\n";
    std::cout << "========================================\n";
    std::cout << "  1. 시료 관리\n";
    std::cout << "  2. 시료 주문\n";
    std::cout << "  3. 주문 승인/거절\n";
    std::cout << "  4. 모니터링\n";
    std::cout << "  5. 출고 처리\n";
    std::cout << "  6. 생산라인 현황\n";
    std::cout << "  0. 종료\n";
    std::cout << "========================================\n";
    std::cout << "선택: ";
    int choice = 0;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return choice;
}

void MainView::showMessage(const char* msg) {
    std::cout << "[알림] " << msg << "\n";
}

void MainView::showError(const char* msg) {
    std::cout << "[오류] " << msg << "\n";
}

void MainView::pause() {
    std::cout << "\n계속하려면 Enter를 누르세요...";
    std::cin.get();
}

void MainView::clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
