#pragma once

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <conio.h>

using namespace std;

void setupConsole();
void hideCursor();
void showCursor();
void clearScreen();
void moveToTop();
char readKey();
