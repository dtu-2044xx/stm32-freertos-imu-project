#include "unity.h"

void setUp() {}
void tearDown() {}

void testCountOnesInByte();
void testInitStateMachine();
void testUpdateStateMachine();
void testPackData();
void testUnpackLog();

int main() {
    UNITY_BEGIN();

    RUN_TEST(testCountOnesInByte);
    RUN_TEST(testInitStateMachine);
    RUN_TEST(testUpdateStateMachine);
    RUN_TEST(testPackData);
    RUN_TEST(testUnpackLog);

    return UNITY_END();
}