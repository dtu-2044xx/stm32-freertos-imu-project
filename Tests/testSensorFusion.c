#include "testSensorFusion.h"
#include "unity.h"
#include "sensorFusion.h"
#include "fixedPoint.h"

static void testMahony() {
    int32_t one  = 1 << FIX12_SHIFT;
    struct sensorData noMagnemometerOne = {one, one, one, one, one, one, 0, 0, 0};
    struct mahonyData noMagnemometerOneResult = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0, 0};
    mahony(noMagnemometerOne, &noMagnemometerOneResult);
    TEST_ASSERT_EQUAL_INT(4096, noMagnemometerOneResult.w);
    TEST_ASSERT_EQUAL_INT(18, noMagnemometerOneResult.x);
    TEST_ASSERT_EQUAL_INT(16, noMagnemometerOneResult.y);
    TEST_ASSERT_EQUAL_INT(17, noMagnemometerOneResult.z);
    
    int32_t minusOne = -1 << FIX12_SHIFT;
    struct sensorData noMagnemometerMinusOne = {minusOne, minusOne, minusOne, minusOne, minusOne, minusOne, 0, 0, 0};
    struct mahonyData noMagnemometerMinusOneResult = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0, 0};
    mahony(noMagnemometerMinusOne, &noMagnemometerMinusOneResult);
    TEST_ASSERT_EQUAL_INT(4096, noMagnemometerMinusOneResult.w);
    TEST_ASSERT_EQUAL_INT(-18, noMagnemometerMinusOneResult.x);
    TEST_ASSERT_EQUAL_INT(-16, noMagnemometerMinusOneResult.y);
    TEST_ASSERT_EQUAL_INT(-17, noMagnemometerMinusOneResult.z);

    uint32_t two = 2 << FIX12_SHIFT;
    struct sensorData magnemometerTwo = {two, two, two, two, two, two, two, two, two};
    struct mahonyData magnemometerTwoResult = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0, 0};
    mahony(magnemometerTwo, &magnemometerTwoResult);
    TEST_ASSERT_EQUAL_INT(4096, magnemometerTwoResult.w);
    TEST_ASSERT_EQUAL_INT(35, magnemometerTwoResult.x);
    TEST_ASSERT_EQUAL_INT(33, magnemometerTwoResult.y);
    TEST_ASSERT_EQUAL_INT(33, magnemometerTwoResult.z);

    uint32_t minusTwo = -2 << FIX12_SHIFT;
    struct sensorData magnemometerMinusTwo = {minusTwo, minusTwo, minusTwo, minusTwo, minusTwo, minusTwo, minusTwo, minusTwo, minusTwo};
    struct mahonyData magnemometerMinusTwoResult = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0, 0};
    mahony(magnemometerMinusTwo, &magnemometerMinusTwoResult);
    TEST_ASSERT_EQUAL_INT(4096, magnemometerMinusTwoResult.w);
    TEST_ASSERT_EQUAL_INT(-34, magnemometerMinusTwoResult.x);
    TEST_ASSERT_EQUAL_INT(-34, magnemometerMinusTwoResult.y);
    TEST_ASSERT_EQUAL_INT(-33, magnemometerMinusTwoResult.z);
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