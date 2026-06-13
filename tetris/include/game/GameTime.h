#pragma once
#include <string>
#include <ctime>

using namespace std;

int    elapsedSeconds(time_t startTime);
int    remainingSeconds(time_t startTime, int challengeSecs);
string formatTime(int totalSeconds);
