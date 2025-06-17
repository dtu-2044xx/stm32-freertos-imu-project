#include "unity.h"

void setUp() {}
void tearDown() {}

void testCountOnesInByte();
void testCheckParity();
void testConvertByteToSWDataChar();

int main() {
    UNITY_BEGIN();

    RUN_TEST(testCountOnesInByte);
    RUN_TEST(testCheckParity);
    RUN_TEST(testConvertByteToSWDataChar);

    return UNITY_END();
}