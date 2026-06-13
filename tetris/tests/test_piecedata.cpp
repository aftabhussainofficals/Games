#include "test_framework.h"
#include "../include/ui/piecedata.h"

// ========================== getPieceShape ===================================

TEST(PieceData, SevenPieceTypes) {
    for (int i = 0; i < 7; i++) {
        Grid s = getPieceShape(i);
        ASSERT_TRUE(!s.empty());
        ASSERT_TRUE(!s[0].empty());
    }
}

TEST(PieceData, OPieceIs2x2) {
    Grid s = getPieceShape(0);
    ASSERT_EQ((int)s.size(), 2);
    ASSERT_EQ((int)s[0].size(), 2);
    for (auto& row : s)
        for (int c : row)
            ASSERT_EQ(c, 1);
}

TEST(PieceData, IPieceIs1x4) {
    Grid s = getPieceShape(1);
    ASSERT_EQ((int)s.size(), 1);
    ASSERT_EQ((int)s[0].size(), 4);
}

TEST(PieceData, TPieceShape) {
    Grid s = getPieceShape(2);
    ASSERT_EQ((int)s.size(), 2);
    ASSERT_EQ((int)s[0].size(), 3);
    ASSERT_EQ(s[0][0], 0); ASSERT_EQ(s[0][1], 1); ASSERT_EQ(s[0][2], 0);
    ASSERT_EQ(s[1][0], 1); ASSERT_EQ(s[1][1], 1); ASSERT_EQ(s[1][2], 1);
}

TEST(PieceData, LPieceShape) {
    Grid s = getPieceShape(3);
    ASSERT_EQ((int)s.size(), 3);
    ASSERT_EQ((int)s[0].size(), 2);
}

TEST(PieceData, JPieceShape) {
    Grid s = getPieceShape(4);
    ASSERT_EQ((int)s.size(), 3);
    ASSERT_EQ((int)s[0].size(), 2);
}

TEST(PieceData, SPieceShape) {
    Grid s = getPieceShape(5);
    ASSERT_EQ((int)s.size(), 2);
    ASSERT_EQ((int)s[0].size(), 3);
    ASSERT_EQ(s[0][0], 0); ASSERT_EQ(s[0][1], 1); ASSERT_EQ(s[0][2], 1);
    ASSERT_EQ(s[1][0], 1); ASSERT_EQ(s[1][1], 1); ASSERT_EQ(s[1][2], 0);
}

TEST(PieceData, ZPieceShape) {
    Grid s = getPieceShape(6);
    ASSERT_EQ((int)s.size(), 2);
    ASSERT_EQ((int)s[0].size(), 3);
    ASSERT_EQ(s[0][0], 1); ASSERT_EQ(s[0][1], 1); ASSERT_EQ(s[0][2], 0);
    ASSERT_EQ(s[1][0], 0); ASSERT_EQ(s[1][1], 1); ASSERT_EQ(s[1][2], 1);
}

// ========================== getPieceColor ===================================

TEST(PieceData, ColorsArePositive) {
    for (int i = 0; i < 7; i++)
        ASSERT_TRUE(getPieceColor(i) > 0);
}

TEST(PieceData, ColorsAreDistinct) {
    for (int i = 0; i < 7; i++)
        for (int j = i + 1; j < 7; j++)
            ASSERT_NE(getPieceColor(i), getPieceColor(j));
}

// ========================== getCountdownRow =================================

TEST(PieceData, CountdownDigitOneNotNull) {
    for (int row = 0; row < 5; row++)
        ASSERT_TRUE(getCountdownRow(1, row) != nullptr);
}

TEST(PieceData, CountdownDigitTwoNotNull) {
    for (int row = 0; row < 5; row++)
        ASSERT_TRUE(getCountdownRow(2, row) != nullptr);
}

TEST(PieceData, CountdownDigitThreeNotNull) {
    for (int row = 0; row < 5; row++)
        ASSERT_TRUE(getCountdownRow(3, row) != nullptr);
}

TEST(PieceData, CountdownDigitZeroIsNull) {
    for (int row = 0; row < 5; row++)
        ASSERT_TRUE(getCountdownRow(0, row) == nullptr);
}

int main() { return RUN_ALL_TESTS(); }
