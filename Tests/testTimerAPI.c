#include "unity.h"
#include "timerAPI.h"

static void testTimer() {
    uint32_t time = getTimerMS();
    sleepFor(500);
    uint32_t elapsed = getTimerMS() - time;
    TEST_ASSERT_TRUE(elapsed >= 500);
}

void runTestTimer() {
    RUN_TEST(testTimer);
}