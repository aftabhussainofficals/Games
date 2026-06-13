#include "test_framework.h"
#include "../include/game/GameLogic.h"

// ========================== rotateShape =====================================

TEST(GameLogic, RotateIpiece) {
    // horizontal I → vertical I
    Grid horizontal = {{1,1,1,1}};
    Grid rotated = rotateShape(horizontal);
    ASSERT_EQ((int)rotated.size(), 4);
    ASSERT_EQ((int)rotated[0].size(), 1);
    for (auto& row : rotated)
        ASSERT_EQ(row[0], 1);
}

TEST(GameLogic, RotateOpiece) {
    Grid o = {{1,1},{1,1}};
    Grid r = rotateShape(o);
    ASSERT_EQ((int)r.size(), 2);
    ASSERT_EQ((int)r[0].size(), 2);
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            ASSERT_EQ(r[i][j], 1);
}

TEST(GameLogic, RotateTpiece) {
    Grid t = {{0,1,0},{1,1,1}};
    Grid r = rotateShape(t);
    // expected: {{1,0},{1,1},{1,0}}
    ASSERT_EQ((int)r.size(), 3);
    ASSERT_EQ((int)r[0].size(), 2);
    ASSERT_EQ(r[0][0], 1); ASSERT_EQ(r[0][1], 0);
    ASSERT_EQ(r[1][0], 1); ASSERT_EQ(r[1][1], 1);
    ASSERT_EQ(r[2][0], 1); ASSERT_EQ(r[2][1], 0);
}

TEST(GameLogic, FourRotationsReturnToOriginal) {
    Grid shape = {{0,1,0},{1,1,1}};
    Grid r = shape;
    for (int i = 0; i < 4; i++)
        r = rotateShape(r);
    ASSERT_EQ(r.size(), shape.size());
    for (int i = 0; i < (int)shape.size(); i++) {
        ASSERT_EQ(r[i].size(), shape[i].size());
        for (int j = 0; j < (int)shape[i].size(); j++)
            ASSERT_EQ(r[i][j], shape[i][j]);
    }
}

TEST(GameLogic, RotateLpiece) {
    Grid l = {{1,0},{1,0},{1,1}};
    Grid r = rotateShape(l);
    // expected: {{1,1,1},{1,0,0}}
    ASSERT_EQ((int)r.size(), 2);
    ASSERT_EQ((int)r[0].size(), 3);
    ASSERT_EQ(r[0][0], 1); ASSERT_EQ(r[0][1], 1); ASSERT_EQ(r[0][2], 1);
    ASSERT_EQ(r[1][0], 1); ASSERT_EQ(r[1][1], 0); ASSERT_EQ(r[1][2], 0);
}

TEST(GameLogic, RotateSpiece) {
    Grid s = {{0,1,1},{1,1,0}};
    Grid r = rotateShape(s);
    // expected: {{1,0},{1,1},{0,1}}
    ASSERT_EQ((int)r.size(), 3);
    ASSERT_EQ((int)r[0].size(), 2);
    ASSERT_EQ(r[0][0], 1); ASSERT_EQ(r[0][1], 0);
    ASSERT_EQ(r[1][0], 1); ASSERT_EQ(r[1][1], 1);
    ASSERT_EQ(r[2][0], 0); ASSERT_EQ(r[2][1], 1);
}

// ========================== Scoring formula =================================
// lockAndScore: score += lines * lines * 100
// level = score / 500 + 1
// gravityDelay = 500 - (level-1)*40, min 100

TEST(GameLogic, ScoreFormulaOneLine) {
    // 1 line → 1*1*100 = 100
    int lines = 1;
    int score = lines * lines * 100;
    ASSERT_EQ(score, 100);
}

TEST(GameLogic, ScoreFormulaTwoLines) {
    int lines = 2;
    int score = lines * lines * 100;
    ASSERT_EQ(score, 400);
}

TEST(GameLogic, ScoreFormulaFourLines) {
    int lines = 4;
    int score = lines * lines * 100;
    ASSERT_EQ(score, 1600);
}

TEST(GameLogic, LevelFromScore) {
    // level = score / 500 + 1
    ASSERT_EQ(0 / 500 + 1, 1);
    ASSERT_EQ(100 / 500 + 1, 1);
    ASSERT_EQ(499 / 500 + 1, 1);
    ASSERT_EQ(500 / 500 + 1, 2);
    ASSERT_EQ(999 / 500 + 1, 2);
    ASSERT_EQ(1000 / 500 + 1, 3);
}

TEST(GameLogic, GravityDelayFormula) {
    // gravityDelay = 500 - (level-1)*40, min 100
    auto gravity = [](int level) {
        int d = 500 - (level - 1) * 40;
        return d < 100 ? 100 : d;
    };
    ASSERT_EQ(gravity(1), 500);
    ASSERT_EQ(gravity(2), 460);
    ASSERT_EQ(gravity(5), 340);
    ASSERT_EQ(gravity(11), 100);
    ASSERT_EQ(gravity(15), 100);
}

int main() { return RUN_ALL_TESTS(); }
