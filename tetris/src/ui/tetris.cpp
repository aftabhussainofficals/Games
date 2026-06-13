#include "../../include/ui/tetris.h"

// setupConsole, hideCursor, showCursor, clearScreen, moveToTop, readKey
// are now provided by shared/ConsoleUtils.h (included via tetris.h)

string pad16(string s) {
    return padRight(truncate(s, 16), 16);
}

void printCentered(string text, int visibleLen, int width) {
    int leftSpaces = (width - visibleLen) / 2;
    for (int i = 0; i < leftSpaces; i++) {
        cout << ' ';
    }
    cout << text;
}
