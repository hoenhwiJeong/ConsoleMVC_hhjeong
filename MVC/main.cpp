#define NOMINMAX
#include <iostream>
#include <windows.h>
#include "controller/SampleController.h"
#include "controller/OrderController.h"
#include "view/MainView.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    SampleController sampleCtrl;
    OrderController  orderCtrl(sampleCtrl);

    while (true) {
        MainView::clearScreen();
        int choice = MainView::showMainMenu();
        switch (choice) {
        case 1: sampleCtrl.run();             break;
        case 2: orderCtrl.run();              break;
        case 3: orderCtrl.runApproval();      break;
        case 4: orderCtrl.runMonitor();       break;
        case 5: orderCtrl.runRelease();       break;
        case 6: orderCtrl.runProductionLine(); break;
        case 0:
            std::cout << "시스템을 종료합니다.\n";
            return 0;
        default:
            MainView::showError("잘못된 메뉴 선택입니다.");
        }
        MainView::pause();
    }
}
