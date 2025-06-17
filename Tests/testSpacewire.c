#include "unity.h"
#include "spacewire.h"

void testCountOnesInByte() {
    TEST_ASSERT_EQUAL_UINT8(1, countOnesInByte(1));
    TEST_ASSERT_EQUAL_UINT8(5, countOnesInByte(47));
    TEST_ASSERT_EQUAL_UINT8(3, countOnesInByte(22));
    TEST_ASSERT_EQUAL_UINT8(6, countOnesInByte(159));
    TEST_ASSERT_EQUAL_UINT8(7, countOnesInByte(254));
}

void testCheckParity() {
    TEST_ASSERT_TRUE_MESSAGE(checkParity(0x02FF),   "Test case 1 failed");
    TEST_ASSERT_TRUE_MESSAGE(checkParity(0x00BF),   "Test case 2 failed");
    TEST_ASSERT_FALSE_MESSAGE(checkParity(0x02B3),  "Test case 3 failed");
}

void testConvertByteToSWDataChar() {
    TEST_ASSERT_EQUAL_UINT16(0xFE66, convertByteToSWDataChar(0x66));
    TEST_ASSERT_EQUAL_UINT16(0xFCBC, convertByteToSWDataChar(0xBC));
    TEST_ASSERT_EQUAL_UINT16(0xFCC7, convertByteToSWDataChar(0xC7));
    TEST_ASSERT_EQUAL_UINT16(0xFE99, convertByteToSWDataChar(0x99));
}