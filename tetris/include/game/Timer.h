#pragma once
#include "../ui/tetris.h"
#include "GameTime.h"

class Timer {
private:
    time_t startTime;
    int    durationSecs;

public:
    Timer(int duration) : durationSecs(duration) {
        startTime = time(nullptr);
    }

    int elapsed()   const { return elapsedSeconds(startTime); }
    int remaining() const { return remainingSeconds(startTime, durationSecs); }
    bool expired()  const { return remaining() == 0; }

    string formatted() const {
        return formatTime(remaining());
    }
};
