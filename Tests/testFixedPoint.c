#include "unity.h"
#include "fixedPoint.h"

static void testConvert2012ToFloat() {
    TEST_ASSERT_EQUAL_FLOAT(0.5f, convert2012ToFloat(1 << (FIX12_SHIFT - 1)));
    TEST_ASSERT_EQUAL_FLOAT(1.5f, convert2012ToFloat((3 << FIX12_SHIFT)/2));
    TEST_ASSERT_EQUAL_FLOAT(-1.5f, convert2012ToFloat((-3 << FIX12_SHIFT)/2));
}

void runTestFixedPoint() {
    RUN_TEST(testConvert2012ToFloat);
}