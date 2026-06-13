#pragma once
#include "BaseGame.h"
#include "GameTime.h"
#include "../../include/db/ScoreDB.h"

// Shared game constants — single source of truth
namespace GameConstants {
    static const int CHALLENGE_SECS = 300;
    static const int TARGET_SCORE   = 1500;
}

class Game : public BaseGame {
public:
    // kept for GameLogic/GameDraw that still reference it
    bool isChallengeMember;

    static const int CHALLENGE_SECS = GameConstants::CHALLENGE_SECS;
    static const int TARGET_SCORE   = GameConstants::TARGET_SCORE;

    Game(bool challenge);
    void run(vector<PlayerRecord>& records, string playerName, string mode);

    virtual bool   isGameOver()       const override { return gameOver; }
    virtual string getTimeDisplay()   const override;
    virtual bool   isChallenge()      const override { return false; }
};
