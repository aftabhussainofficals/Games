#include "test_framework.h"
#include "../include/db/ScoreDB.h"
#include <fstream>
#include <cstdio>

// The production code uses a global `DB_FILE`. Override it for tests.
extern string DB_FILE;

static const string TEST_DB = "/tmp/test_scores.json";

struct ScopedDB {
    ScopedDB()  { DB_FILE = TEST_DB; std::remove(TEST_DB.c_str()); }
    ~ScopedDB() { std::remove(TEST_DB.c_str()); }
};

// ========================== extractValue ====================================
// extractValue is defined in ScoreDB.cpp; declare it here for testing.
string extractValue(string json, string key);

TEST(ScoreDB, ExtractStringValue) {
    string json = R"({ "name": "Alice", "games": 3 })";
    ASSERT_STREQ(extractValue(json, "name"), "Alice");
}

TEST(ScoreDB, ExtractIntValue) {
    // extractValue reads until ',' or '}'; trailing whitespace is kept.
    // Production code handles this via stoi("0" + value).
    string json = R"({ "name": "Bob", "games": 5 })";
    string val = extractValue(json, "games");
    ASSERT_EQ(stoi("0" + val), 5);
}

TEST(ScoreDB, ExtractMissingKey) {
    string json = R"({ "name": "Eve" })";
    ASSERT_STREQ(extractValue(json, "highScore"), "");
}

TEST(ScoreDB, ExtractLastField) {
    string json = R"({ "name": "Carol", "lastMode": "Challenge" })";
    ASSERT_STREQ(extractValue(json, "lastMode"), "Challenge");
}

TEST(ScoreDB, ExtractIntInMiddle) {
    string json = R"({ "name": "Dan", "highScore": 9999, "highLevel": 5 })";
    ASSERT_STREQ(extractValue(json, "highScore"), "9999");
}

// ========================== PlayerRecord ====================================

TEST(ScoreDB, PlayerRecordDefaults) {
    PlayerRecord pr;
    ASSERT_EQ(pr.getGames(), 0);
    ASSERT_EQ(pr.getHighScore(), 0);
    ASSERT_EQ(pr.getHighLevel(), 1);
    ASSERT_STREQ(pr.getLastMode(), "Normal");
}

TEST(ScoreDB, PlayerRecordConstructor) {
    PlayerRecord pr("Alice", 5, 1200, 3, "Challenge");
    ASSERT_STREQ(pr.getName(), "Alice");
    ASSERT_EQ(pr.getGames(), 5);
    ASSERT_EQ(pr.getHighScore(), 1200);
    ASSERT_EQ(pr.getHighLevel(), 3);
    ASSERT_STREQ(pr.getLastMode(), "Challenge");
}

TEST(ScoreDB, IncrementGames) {
    PlayerRecord pr("Bob", 0, 0, 1, "Normal");
    pr.incrementGames();
    ASSERT_EQ(pr.getGames(), 1);
    pr.incrementGames();
    ASSERT_EQ(pr.getGames(), 2);
}

TEST(ScoreDB, UpdateHighScoreOnlyIfHigher) {
    PlayerRecord pr("Carol", 1, 500, 2, "Normal");
    pr.updateHighScore(300);
    ASSERT_EQ(pr.getHighScore(), 500);
    pr.updateHighScore(800);
    ASSERT_EQ(pr.getHighScore(), 800);
}

TEST(ScoreDB, UpdateHighLevelOnlyIfHigher) {
    PlayerRecord pr("Dan", 1, 100, 3, "Normal");
    pr.updateHighLevel(2);
    ASSERT_EQ(pr.getHighLevel(), 3);
    pr.updateHighLevel(5);
    ASSERT_EQ(pr.getHighLevel(), 5);
}

TEST(ScoreDB, SetName) {
    PlayerRecord pr;
    pr.setName("Zara");
    ASSERT_STREQ(pr.getName(), "Zara");
}

TEST(ScoreDB, SetLastMode) {
    PlayerRecord pr;
    pr.setLastMode("Challenge");
    ASSERT_STREQ(pr.getLastMode(), "Challenge");
}

// ========================== loadScores / saveScores =========================

TEST(ScoreDB, LoadEmptyReturnsEmpty) {
    ScopedDB db;
    auto records = loadScores();
    ASSERT_EQ((int)records.size(), 0);
}

TEST(ScoreDB, SaveAndLoadRoundTrip) {
    ScopedDB db;
    vector<PlayerRecord> records;
    records.push_back(PlayerRecord("Alice", 3, 1200, 4, "Normal"));
    records.push_back(PlayerRecord("Bob",   1,  500, 2, "Challenge"));
    saveScores(records);

    auto loaded = loadScores();
    ASSERT_EQ((int)loaded.size(), 2);
    ASSERT_STREQ(loaded[0].getName(), "Alice");
    ASSERT_EQ(loaded[0].getGames(), 3);
    ASSERT_EQ(loaded[0].getHighScore(), 1200);
    ASSERT_EQ(loaded[0].getHighLevel(), 4);
    ASSERT_STREQ(loaded[0].getLastMode(), "Normal");
    ASSERT_STREQ(loaded[1].getName(), "Bob");
    ASSERT_EQ(loaded[1].getHighScore(), 500);
    ASSERT_STREQ(loaded[1].getLastMode(), "Challenge");
}

TEST(ScoreDB, SaveOverwritesExistingFile) {
    ScopedDB db;
    vector<PlayerRecord> r1;
    r1.push_back(PlayerRecord("Eve", 1, 100, 1, "Normal"));
    saveScores(r1);

    vector<PlayerRecord> r2;
    r2.push_back(PlayerRecord("Frank", 2, 200, 2, "Challenge"));
    saveScores(r2);

    auto loaded = loadScores();
    ASSERT_EQ((int)loaded.size(), 1);
    ASSERT_STREQ(loaded[0].getName(), "Frank");
}

// ========================== updatePlayer ====================================

TEST(ScoreDB, UpdatePlayerNewPlayer) {
    ScopedDB db;
    vector<PlayerRecord> records;
    updatePlayer(records, "Alice", 500, 2, "Normal");
    ASSERT_EQ((int)records.size(), 1);
    ASSERT_STREQ(records[0].getName(), "Alice");
    ASSERT_EQ(records[0].getHighScore(), 500);
    ASSERT_EQ(records[0].getGames(), 1);
}

TEST(ScoreDB, UpdatePlayerExistingPlayerBetterScore) {
    ScopedDB db;
    vector<PlayerRecord> records;
    records.push_back(PlayerRecord("Bob", 2, 300, 2, "Normal"));
    updatePlayer(records, "Bob", 800, 4, "Challenge");
    ASSERT_EQ((int)records.size(), 1);
    ASSERT_EQ(records[0].getGames(), 3);
    ASSERT_EQ(records[0].getHighScore(), 800);
    ASSERT_EQ(records[0].getHighLevel(), 4);
    ASSERT_STREQ(records[0].getLastMode(), "Challenge");
}

TEST(ScoreDB, UpdatePlayerExistingPlayerWorseScore) {
    ScopedDB db;
    vector<PlayerRecord> records;
    records.push_back(PlayerRecord("Carol", 5, 1000, 5, "Normal"));
    updatePlayer(records, "Carol", 200, 1, "Normal");
    ASSERT_EQ(records[0].getGames(), 6);
    ASSERT_EQ(records[0].getHighScore(), 1000);
    ASSERT_EQ(records[0].getHighLevel(), 5);
}

TEST(ScoreDB, UpdatePlayerMultiplePlayers) {
    ScopedDB db;
    vector<PlayerRecord> records;
    updatePlayer(records, "Alice", 100, 1, "Normal");
    updatePlayer(records, "Bob",   200, 2, "Normal");
    updatePlayer(records, "Alice", 300, 3, "Challenge");
    ASSERT_EQ((int)records.size(), 2);
    ASSERT_EQ(records[0].getHighScore(), 300);
    ASSERT_EQ(records[0].getGames(), 2);
}

int main() { return RUN_ALL_TESTS(); }
