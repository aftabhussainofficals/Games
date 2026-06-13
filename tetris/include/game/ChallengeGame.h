#pragma once
#include "Game.h"
#include "Timer.h"

class ChallengeGame : public Game {
public:
    Timer timer;

    ChallengeGame()
        : Game(true), timer(GameConstants::CHALLENGE_SECS) {}

    virtual bool isGameOver() const override {
        return gameOver || timer.expired() || score >= GameConstants::TARGET_SCORE;
    }

    virtual string getTimeDisplay() const override {
        return timer.formatted();
    }

    virtual bool isChallenge() const override { return true; }

    bool hasWon() const { return score >= GameConstants::TARGET_SCORE; }
};
