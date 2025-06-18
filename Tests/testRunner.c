#include "unity.h"

void setUp() {}
void tearDown() {}

void testCountOnesInByte();
void testCheckParity();
void testConvertByteToSWDataChar();
void testInitStateMachine();
void testUpdateStateMachine();

int main() {
    UNITY_BEGIN();

    RUN_TEST(testCountOnesInByte);
    RUN_TEST(testCheckParity);
    RUN_TEST(testConvertByteToSWDataChar);
    RUN_TEST(testInitStateMachine);
    RUN_TEST(testUpdateStateMachine);

    return UNITY_END();
}