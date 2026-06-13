#include "ConsoleUtils.h"

void setupConsole() {
    SetConsoleOutputCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    srand(time(nullptr));
}

void hideCursor() {
    cout << "\033[?25l";
}

void showCursor() {
    cout << "\033[?25h";
}

void clearScreen() {
    cout << "\033[2J";
}

void moveToTop() {
    cout << "\033[H";
}

char readKey() {
    char c = _getch();
    if (c == 0 || c == -32) {
        char c2 = _getch();
        if (c2 == 72) return 'w';  // up arrow
        if (c2 == 80) return 's';  // down arrow
        if (c2 == 75) return 'a';  // left arrow
        if (c2 == 77) return 'd';  // right arrow
    }
    return tolower(c);
}
