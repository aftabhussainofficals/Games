#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <windows.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>

#include "../../../shared/ConsoleUtils.h"
#include "../../../shared/StringUtils.h"

using namespace std;

// a 2D grid of ints — used for piece shapes and the board
typedef vector<vector<int>> Grid;

// Legacy wrappers — delegate to shared ConsoleUtils
inline void moveTop() { moveToTop(); }

string pad16(string s);
void   printCentered(string text, int visibleLen, int width = 40);
