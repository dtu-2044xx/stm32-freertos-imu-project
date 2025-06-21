#include "testSensorFusion.h"
#include "unity.h"
#include "sensorFusion.h"
#include "fixedPoint.h"

static void testMahony() {
    int32_t one  = 1 << FIX12_SHIFT;
    struct sensorData noMagnemometerOne = {one, one, one, one, one, one, 0, 0, 0};
    struct mahonyData noMagnemometerOneResult = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0, 0};
    mahony(noMagnemometerOne, &noMagnemometerOneResult);
    TEST_ASSERT_EQUAL_INT(noMagnemometerOneResult.q0, 4096);
    TEST_ASSERT_EQUAL_INT(noMagnemometerOneResult.q1, 21);
    TEST_ASSERT_EQUAL_INT(noMagnemometerOneResult.q2, 12);
    TEST_ASSERT_EQUAL_INT(noMagnemometerOneResult.q3, 17);
    
    int32_t minusOne = -1 << FIX12_SHIFT;
    struct sensorData noMagnemometerMinusOne = {minusOne, minusOne, minusOne, minusOne, minusOne, minusOne, 0, 0, 0};
    struct mahonyData noMagnemometerMinusOneResult = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0, 0};
    mahony(noMagnemometerMinusOne, &noMagnemometerMinusOneResult);
    TEST_ASSERT_EQUAL_INT(noMagnemometerMinusOneResult.q0, 4096);
    TEST_ASSERT_EQUAL_INT(noMagnemometerMinusOneResult.q1, -22);
    TEST_ASSERT_EQUAL_INT(noMagnemometerMinusOneResult.q2, -13);
    TEST_ASSERT_EQUAL_INT(noMagnemometerMinusOneResult.q3, -17);

    uint32_t two = 2 << FIX12_SHIFT;
    struct sensorData magnemometerTwo = {two, two, two, two, two, two, two, two, two};
    struct mahonyData magnemometerTwoResult = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0, 0};
    mahony(magnemometerTwo, &magnemometerTwoResult);
    TEST_ASSERT_EQUAL_INT(magnemometerTwoResult.q0, 4096);
    TEST_ASSERT_EQUAL_INT(magnemometerTwoResult.q1, 41);
    TEST_ASSERT_EQUAL_INT(magnemometerTwoResult.q2, 30);
    TEST_ASSERT_EQUAL_INT(magnemometerTwoResult.q3, 29);

    uint32_t minusTwo = -2 << FIX12_SHIFT;
    struct sensorData magnemometerMinusTwo = {minusTwo, minusTwo, minusTwo, minusTwo, minusTwo, minusTwo, minusTwo, minusTwo, minusTwo};
    struct mahonyData magnemometerMinusTwoResult = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0, 0};
    mahony(magnemometerMinusTwo, &magnemometerMinusTwoResult);
    TEST_ASSERT_EQUAL_INT(magnemometerMinusTwoResult.q0, 4096);
    TEST_ASSERT_EQUAL_INT(magnemometerMinusTwoResult.q1, -37);
    TEST_ASSERT_EQUAL_INT(magnemometerMinusTwoResult.q2, -36);
    TEST_ASSERT_EQUAL_INT(magnemometerMinusTwoResult.q3, -30);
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