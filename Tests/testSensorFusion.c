#include "testSensorFusion.h"
#include "unity.h"
#include "sensorFusion.h"
#include "fixedPoint.h"

static void testMahony() {
    int32_t one  = 1 << FIX12_SHIFT;
    struct sensorData noMagnetometerOne = {one, one, one, one, one, one, 0, 0, 0};
    struct mahonyData noMagnetometerOneResult = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0, 0};
    mahony(noMagnetometerOne, &noMagnetometerOneResult);
    TEST_ASSERT_EQUAL_INT(4096, noMagnetometerOneResult.w);
    TEST_ASSERT_EQUAL_INT(18, noMagnetometerOneResult.x);
    TEST_ASSERT_EQUAL_INT(16, noMagnetometerOneResult.y);
    TEST_ASSERT_EQUAL_INT(17, noMagnetometerOneResult.z);
    
    int32_t minusOne = -1 << FIX12_SHIFT;
    struct sensorData noMagnetometerMinusOne = {minusOne, minusOne, minusOne, minusOne, minusOne, minusOne, 0, 0, 0};
    struct mahonyData noMagnetometerMinusOneResult = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0, 0};
    mahony(noMagnetometerMinusOne, &noMagnetometerMinusOneResult);
    TEST_ASSERT_EQUAL_INT(4096, noMagnetometerMinusOneResult.w);
    TEST_ASSERT_EQUAL_INT(-18, noMagnetometerMinusOneResult.x);
    TEST_ASSERT_EQUAL_INT(-16, noMagnetometerMinusOneResult.y);
    TEST_ASSERT_EQUAL_INT(-17, noMagnetometerMinusOneResult.z);

    uint32_t two = 2 << FIX12_SHIFT;
    struct sensorData magnetometerTwo = {two, two, two, two, two, two, two, two, two};
    struct mahonyData magnetometerTwoResult = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0, 0};
    mahony(magnetometerTwo, &magnetometerTwoResult);
    TEST_ASSERT_EQUAL_INT(4096, magnetometerTwoResult.w);
    TEST_ASSERT_EQUAL_INT(35, magnetometerTwoResult.x);
    TEST_ASSERT_EQUAL_INT(33, magnetometerTwoResult.y);
    TEST_ASSERT_EQUAL_INT(33, magnetometerTwoResult.z);

    uint32_t minusTwo = -2 << FIX12_SHIFT;
    struct sensorData magnetometerMinusTwo = {minusTwo, minusTwo, minusTwo, minusTwo, minusTwo, minusTwo, minusTwo, minusTwo, minusTwo};
    struct mahonyData magnetometerMinusTwoResult = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0, 0};
    mahony(magnetometerMinusTwo, &magnetometerMinusTwoResult);
    TEST_ASSERT_EQUAL_INT(4096, magnetometerMinusTwoResult.w);
    TEST_ASSERT_EQUAL_INT(-34, magnetometerMinusTwoResult.x);
    TEST_ASSERT_EQUAL_INT(-34, magnetometerMinusTwoResult.y);
    TEST_ASSERT_EQUAL_INT(-33, magnetometerMinusTwoResult.z);
}

static void testSqrtApproximation() {
    int32_t three = sqrtApproximation(9 << FIX12_SHIFT);
    TEST_ASSERT_EQUAL_INT(three, 3 << FIX12_SHIFT);

    TEST_ASSERT_EQUAL_INT(0, sqrtApproximation(0));

    TEST_ASSERT_EQUAL_INT(12952, sqrtApproximation(10 << FIX12_SHIFT));
}

void runTestSensorFusion() {
    RUN_TEST(testSqrtApproximation);
    RUN_TEST(testMahony);
}