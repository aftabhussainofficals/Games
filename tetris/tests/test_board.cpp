#include "test_framework.h"
#include "../include/core/Board.h"

// --- Helper: build a Piece with a known shape at a given position -----------
static Piece makePiece(Grid shape, int col, int row, int typeIdx = 0) {
    Piece p;
    p.shape     = shape;
    p.col       = col;
    p.row       = row;
    p.typeIndex = typeIdx;
    return p;
}

// ========================== Board construction ==============================

TEST(Board, DefaultGridDimensions) {
    Board b;
    ASSERT_EQ((int)b.grid.size(), Board::HEIGHT);
    for (auto& row : b.grid)
        ASSERT_EQ((int)row.size(), Board::WIDTH);
}

TEST(Board, DefaultGridAllZeros) {
    Board b;
    for (int r = 0; r < Board::HEIGHT; r++)
        for (int c = 0; c < Board::WIDTH; c++)
            ASSERT_EQ(b.grid[r][c], 0);
}

// ========================== hasCollision ====================================

TEST(Board, NoCollisionInCenter) {
    Board b;
    // single-cell piece in the middle of the board
    Piece p = makePiece({{1}}, 5, 5);
    ASSERT_FALSE(b.hasCollision(p, 5, 5));
}

TEST(Board, CollisionLeftWall) {
    Board b;
    Piece p = makePiece({{1}}, 0, 0);
    ASSERT_TRUE(b.hasCollision(p, -1, 0));
}

TEST(Board, CollisionRightWall) {
    Board b;
    Piece p = makePiece({{1}}, 0, 0);
    ASSERT_TRUE(b.hasCollision(p, Board::WIDTH, 0));
}

TEST(Board, CollisionFloor) {
    Board b;
    Piece p = makePiece({{1}}, 0, 0);
    ASSERT_TRUE(b.hasCollision(p, 0, Board::HEIGHT));
}

TEST(Board, CollisionCeiling) {
    Board b;
    Piece p = makePiece({{1}}, 0, 0);
    ASSERT_TRUE(b.hasCollision(p, 0, -1));
}

TEST(Board, CollisionWithOccupiedCell) {
    Board b;
    b.grid[5][5] = 1;
    Piece p = makePiece({{1}}, 0, 0);
    ASSERT_TRUE(b.hasCollision(p, 5, 5));
}

TEST(Board, NoCollisionSkipsEmptyShapeCells) {
    Board b;
    b.grid[5][5] = 1;
    // shape has a zero cell over the occupied square
    Piece p = makePiece({{0, 1}}, 0, 0);
    ASSERT_FALSE(b.hasCollision(p, 5, 5));
}

TEST(Board, CollisionMultiCellPiece) {
    Board b;
    // 2x2 O-piece at the right edge — rightmost column overflows
    Piece p = makePiece({{1,1},{1,1}}, 0, 0);
    ASSERT_TRUE(b.hasCollision(p, Board::WIDTH - 1, 0));
}

// ========================== lockPiece =======================================

TEST(Board, LockPieceSingleCell) {
    Board b;
    Piece p = makePiece({{1}}, 3, 4, 2);
    b.lockPiece(p);
    ASSERT_EQ(b.grid[4][3], 3);  // typeIndex + 1
}

TEST(Board, LockPieceMultiCell) {
    Board b;
    Piece p = makePiece({{1,1},{1,1}}, 0, 0, 0);
    b.lockPiece(p);
    ASSERT_EQ(b.grid[0][0], 1);
    ASSERT_EQ(b.grid[0][1], 1);
    ASSERT_EQ(b.grid[1][0], 1);
    ASSERT_EQ(b.grid[1][1], 1);
}

TEST(Board, LockPieceRespectsShape) {
    Board b;
    // T-piece shape: {{0,1,0},{1,1,1}}
    Piece p = makePiece({{0,1,0},{1,1,1}}, 2, 3, 4);
    b.lockPiece(p);
    ASSERT_EQ(b.grid[3][2], 0);  // shape[0][0] == 0 → no write
    ASSERT_EQ(b.grid[3][3], 5);  // shape[0][1] == 1
    ASSERT_EQ(b.grid[3][4], 0);  // shape[0][2] == 0
    ASSERT_EQ(b.grid[4][2], 5);
    ASSERT_EQ(b.grid[4][3], 5);
    ASSERT_EQ(b.grid[4][4], 5);
}

// ========================== clearFullLines ===================================

TEST(Board, ClearNoLines) {
    Board b;
    ASSERT_EQ(b.clearFullLines(), 0);
}

TEST(Board, ClearOneLine) {
    Board b;
    // fill the bottom row
    for (int c = 0; c < Board::WIDTH; c++)
        b.grid[Board::HEIGHT - 1][c] = 1;
    int cleared = b.clearFullLines();
    ASSERT_EQ(cleared, 1);
    // bottom row should now be empty (shifted down from above)
    for (int c = 0; c < Board::WIDTH; c++)
        ASSERT_EQ(b.grid[Board::HEIGHT - 1][c], 0);
}

TEST(Board, ClearTwoLines) {
    Board b;
    for (int c = 0; c < Board::WIDTH; c++) {
        b.grid[Board::HEIGHT - 1][c] = 1;
        b.grid[Board::HEIGHT - 2][c] = 2;
    }
    ASSERT_EQ(b.clearFullLines(), 2);
}

TEST(Board, ClearFourLines) {
    Board b;
    for (int r = Board::HEIGHT - 4; r < Board::HEIGHT; r++)
        for (int c = 0; c < Board::WIDTH; c++)
            b.grid[r][c] = 1;
    ASSERT_EQ(b.clearFullLines(), 4);
}

TEST(Board, ClearLinePreservesAboveRows) {
    Board b;
    // place a marker in the row above the full row
    b.grid[Board::HEIGHT - 2][0] = 7;
    for (int c = 0; c < Board::WIDTH; c++)
        b.grid[Board::HEIGHT - 1][c] = 1;
    b.clearFullLines();
    // marker should have shifted down to the last row
    ASSERT_EQ(b.grid[Board::HEIGHT - 1][0], 7);
}

TEST(Board, PartialLineNotCleared) {
    Board b;
    for (int c = 0; c < Board::WIDTH - 1; c++)
        b.grid[Board::HEIGHT - 1][c] = 1;
    // leave last column empty
    ASSERT_EQ(b.clearFullLines(), 0);
}

// ========================== getGhostRow =====================================

TEST(Board, GhostRowEmptyBoard) {
    Board b;
    Piece p = makePiece({{1}}, 5, 0);
    int ghost = b.getGhostRow(p);
    ASSERT_EQ(ghost, Board::HEIGHT - 1);
}

TEST(Board, GhostRowStopsAtOccupied) {
    Board b;
    b.grid[10][5] = 1;
    Piece p = makePiece({{1}}, 5, 0);
    int ghost = b.getGhostRow(p);
    ASSERT_EQ(ghost, 9);
}

TEST(Board, GhostRowStopsAtFloorForMultiRowPiece) {
    Board b;
    // 2-row piece
    Piece p = makePiece({{1},{1}}, 3, 0);
    int ghost = b.getGhostRow(p);
    ASSERT_EQ(ghost, Board::HEIGHT - 2);
}

// ============================================================================

int main() { return RUN_ALL_TESTS(); }
