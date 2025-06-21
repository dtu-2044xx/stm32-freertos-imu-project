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
void testTimer();
void testPackLog();
void testQuaternionPayload();

int main() {
    UNITY_BEGIN();

    RUN_TEST(testCountOnesInByte);
    RUN_TEST(testInitStateMachine);
    RUN_TEST(testPrepareNextPac);
    RUN_TEST(testUpdateStateMachine);
    RUN_TEST(testPackData);
    RUN_TEST(testPackLog);
    RUN_TEST(testUnpackLog);
    RUN_TEST(testSqrtApproximation);
    RUN_TEST(testMahony);
    RUN_TEST(testTimer);
    RUN_TEST(testQuaternionPayload);

    return UNITY_END();
}