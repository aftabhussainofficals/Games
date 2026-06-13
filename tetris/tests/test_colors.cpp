#include "test_framework.h"
#include "../include/ui/colors.h"

// ========================== colorCode =======================================

TEST(Colors, CodeForRed) {
    ASSERT_STREQ(colorCode(31), "\033[31m");
}

TEST(Colors, CodeForGreen) {
    ASSERT_STREQ(colorCode(32), "\033[32m");
}

TEST(Colors, CodeForZero) {
    ASSERT_STREQ(colorCode(0), "\033[0m");
}

// ========================== resetStr ========================================

TEST(Colors, ResetString) {
    ASSERT_STREQ(resetStr(), "\033[0m");
}

// ========================== boldText ========================================

TEST(Colors, BoldWrapsText) {
    string result = boldText("hello");
    ASSERT_STREQ(result, "\033[1mhello\033[0m");
}

TEST(Colors, BoldEmptyString) {
    string result = boldText("");
    ASSERT_STREQ(result, "\033[1m\033[0m");
}

int main() { return RUN_ALL_TESTS(); }
