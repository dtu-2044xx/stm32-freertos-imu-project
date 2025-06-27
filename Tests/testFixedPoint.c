#include "unity.h"
#include "fixedPoint.h"

static void testConvertFixedPointToFloat() {
    TEST_ASSERT_EQUAL_FLOAT(0.5f, convertFixedPointToFloat(1 << (FIX12_SHIFT - 1)));
    TEST_ASSERT_EQUAL_FLOAT(1.5f, convertFixedPointToFloat((3 << FIX12_SHIFT) / 2));
    TEST_ASSERT_EQUAL_FLOAT(-1.5f, convertFixedPointToFloat((-3 << FIX12_SHIFT) / 2));
}

void runTestFixedPoint() {
    RUN_TEST(testConvertFixedPointToFloat);
}