#include "unity.h"

void setUp() {}
void tearDown() {}

void testCountOnesInByte();
void testInitStateMachine();
void testPrepareNextPac();
void testUpdateStateMachine();
void testPackData();
void testUnpackLog();
void testSqrtApproximation();
void testMahony();

int main() {
    UNITY_BEGIN();

    RUN_TEST(testCountOnesInByte);
    RUN_TEST(testInitStateMachine);
    RUN_TEST(testPrepareNextPac);
    RUN_TEST(testUpdateStateMachine);
    RUN_TEST(testPackData);
    RUN_TEST(testUnpackLog);
    RUN_TEST(testSqrtApproximation);
    RUN_TEST(testMahony);

    return UNITY_END();
}