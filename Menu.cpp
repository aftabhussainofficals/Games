#include "Game.h"
#include "shared/ConsoleUtils.h"

void drawMenu(int selected, vector<Game*>& allGames) {
    clearScreen();
    moveToTop();
    cout << "\n";
    cout << "   ==============================\n";
    cout << "  |         GAME  HUB            |\n";
    cout << "   ==============================\n\n";

    for (int i = 0; i < 5; i++) {
        string label;
        if      (i < 3)  label = allGames[i]->getTitle();
        else if (i == 3) label = "Random Game";
        else             label = "Exit";

        if (i == selected)
            cout << "  \033[32m > " << label << " \033[0m\n";
        else
            cout << "     " << label << "\n";
    }

    cout << "\n  W/S to navigate, ENTER to select\n";
}

int main() {
    setupConsole();
    hideCursor();

    vector<Game*> allGames = {
        new TetrisGame(),
        new UnavailableGame("Snake"),
        new UnavailableGame("Breakout")
    };

    int selected = 0;
    const int TOTAL = 5;

    drawMenu(selected, allGames);

    while (true) {
        char key = readKey();

        if (key == 'w') {
            selected = (selected - 1 + TOTAL) % TOTAL;
            drawMenu(selected, allGames);
        } else if (key == 's') {
            selected = (selected + 1) % TOTAL;
            drawMenu(selected, allGames);
        } else if (key == '\r' || key == '\n') {
            if (selected >= 0 && selected <= 2) {
                allGames[selected]->play();
            } else if (selected == 3) {
                int idx = rand() % 3;
                clearScreen();
                moveToTop();
                cout << "\n  \033[33mRandomly selected: \033[32m"
                     << allGames[idx]->getTitle() << "\033[0m\n\n";
                allGames[idx]->play();
            } else if (selected == 4) {
                break;
            }
            drawMenu(selected, allGames);
        }
    }

    for (Game* g : allGames) delete g;
    clearScreen();
    moveToTop();
    cout << "\n  Goodbye!\n\n";
    showCursor();
    return 0;
}
