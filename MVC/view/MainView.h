#pragma once

class MainView {
public:
    static int  showMainMenu();
    static void showMessage(const char* msg);
    static void showError(const char* msg);
    static void pause();
    static void clearScreen();
};
