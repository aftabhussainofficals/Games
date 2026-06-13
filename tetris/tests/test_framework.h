#pragma once
// Minimal single-header test framework for the Tetris project.
// Usage:
//   TEST(SuiteName, TestName) { ASSERT_EQ(1, 1); }
//   int main() { return RUN_ALL_TESTS(); }

#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <cstring>

struct TestCase {
    std::string suite;
    std::string name;
    std::function<void()> body;
};

inline std::vector<TestCase>& testRegistry() {
    static std::vector<TestCase> cases;
    return cases;
}

inline int& failCount() { static int n = 0; return n; }
inline int& passCount() { static int n = 0; return n; }

struct TestRegistrar {
    TestRegistrar(const char* suite, const char* name, std::function<void()> fn) {
        testRegistry().push_back({suite, name, fn});
    }
};

#define TEST(suite, name)                                                       \
    static void test_##suite##_##name();                                        \
    static TestRegistrar reg_##suite##_##name(#suite, #name, test_##suite##_##name); \
    static void test_##suite##_##name()

#define ASSERT_TRUE(cond) do {                                                  \
    if (!(cond)) {                                                              \
        std::cerr << "  FAIL: " << __FILE__ << ":" << __LINE__                  \
                  << " ASSERT_TRUE(" #cond ") failed\n";                        \
        failCount()++; return;                                                  \
    }                                                                           \
} while(0)

#define ASSERT_FALSE(cond) ASSERT_TRUE(!(cond))

#define ASSERT_EQ(a, b) do {                                                    \
    auto _a = (a); auto _b = (b);                                              \
    if (_a != _b) {                                                             \
        std::cerr << "  FAIL: " << __FILE__ << ":" << __LINE__                  \
                  << " ASSERT_EQ(" #a ", " #b ") — got "                        \
                  << _a << " vs " << _b << "\n";                                \
        failCount()++; return;                                                  \
    }                                                                           \
} while(0)

#define ASSERT_NE(a, b) do {                                                    \
    auto _a = (a); auto _b = (b);                                              \
    if (_a == _b) {                                                             \
        std::cerr << "  FAIL: " << __FILE__ << ":" << __LINE__                  \
                  << " ASSERT_NE(" #a ", " #b ") — both equal " << _a << "\n";  \
        failCount()++; return;                                                  \
    }                                                                           \
} while(0)

#define ASSERT_GE(a, b) do {                                                    \
    auto _a = (a); auto _b = (b);                                              \
    if (_a < _b) {                                                              \
        std::cerr << "  FAIL: " << __FILE__ << ":" << __LINE__                  \
                  << " ASSERT_GE(" #a ", " #b ") — got "                        \
                  << _a << " < " << _b << "\n";                                 \
        failCount()++; return;                                                  \
    }                                                                           \
} while(0)

#define ASSERT_LE(a, b) do {                                                    \
    auto _a = (a); auto _b = (b);                                              \
    if (_a > _b) {                                                              \
        std::cerr << "  FAIL: " << __FILE__ << ":" << __LINE__                  \
                  << " ASSERT_LE(" #a ", " #b ") — got "                        \
                  << _a << " > " << _b << "\n";                                 \
        failCount()++; return;                                                  \
    }                                                                           \
} while(0)

#define ASSERT_STREQ(a, b) do {                                                 \
    std::string _a(a); std::string _b(b);                                      \
    if (_a != _b) {                                                             \
        std::cerr << "  FAIL: " << __FILE__ << ":" << __LINE__                  \
                  << " ASSERT_STREQ — \"" << _a << "\" vs \"" << _b << "\"\n";  \
        failCount()++; return;                                                  \
    }                                                                           \
} while(0)

inline int RUN_ALL_TESTS() {
    int total = testRegistry().size();
    std::cout << "Running " << total << " test(s)...\n\n";
    for (auto& tc : testRegistry()) {
        std::cout << "[" << tc.suite << "::" << tc.name << "] ";
        int before = failCount();
        tc.body();
        if (failCount() == before) {
            passCount()++;
            std::cout << "PASSED\n";
        }
    }
    std::cout << "\n=== Results: " << passCount() << " passed, "
              << failCount() << " failed, " << total << " total ===\n";
    return failCount() > 0 ? 1 : 0;
}
