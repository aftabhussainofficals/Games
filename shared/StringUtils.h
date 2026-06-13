#pragma once

#include <string>

using namespace std;

string padRight(const string& s, int width, char fill = ' ');
string padLeft(const string& s, int width, char fill = ' ');
string truncate(const string& s, int maxLen);
