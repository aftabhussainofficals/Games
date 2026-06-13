#include "test_framework.h"
#include "../include/game/GameTime.h"

// ========================== formatTime ======================================

TEST(GameTime, FormatZero) {
    ASSERT_STREQ(formatTime(0), "00:00");
}

TEST(GameTime, FormatOneSecond) {
    ASSERT_STREQ(formatTime(1), "00:01");
}

TEST(GameTime, FormatOneMinute) {
    ASSERT_STREQ(formatTime(60), "01:00");
}

TEST(GameTime, FormatMixed) {
    ASSERT_STREQ(formatTime(125), "02:05");
}

TEST(GameTime, FormatLargeValue) {
    ASSERT_STREQ(formatTime(3661), "61:01");
}

TEST(GameTime, FormatTenMinutes) {
    ASSERT_STREQ(formatTime(600), "10:00");
}

TEST(GameTime, FormatNineMinutesFiftyNine) {
    ASSERT_STREQ(formatTime(599), "09:59");
}

// ========================== elapsedSeconds ==================================

TEST(GameTime, ElapsedIsNonNegative) {
    time_t start = time(nullptr);
    int e = elapsedSeconds(start);
    ASSERT_GE(e, 0);
}

TEST(GameTime, ElapsedPastStartIsPositive) {
    time_t start = time(nullptr) - 10;
    int e = elapsedSeconds(start);
    ASSERT_GE(e, 10);
}

// ========================== remainingSeconds ================================

TEST(GameTime, RemainingFullDuration) {
    time_t start = time(nullptr);
    int r = remainingSeconds(start, 300);
    // should be close to 300 (within a second)
    ASSERT_GE(r, 299);
    ASSERT_LE(r, 300);
}

TEST(GameTime, RemainingClampsToZero) {
    time_t start = time(nullptr) - 1000;
    int r = remainingSeconds(start, 300);
    ASSERT_EQ(r, 0);
}

TEST(GameTime, RemainingMidway) {
    time_t start = time(nullptr) - 100;
    int r = remainingSeconds(start, 300);
    ASSERT_GE(r, 199);
    ASSERT_LE(r, 201);
}

int main() { return RUN_ALL_TESTS(); }
