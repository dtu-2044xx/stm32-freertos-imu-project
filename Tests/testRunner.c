#include "unity.h"

void testAddNums();

int main() {
    UNITY_BEGIN();

    RUN_TEST(testAddNums);

    return UNITY_END();
}