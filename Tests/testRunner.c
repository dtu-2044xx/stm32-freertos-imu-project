#include "unity.h"
#include "testCommunication.h"
#include "testSensorFusion.h"
#include "testTimerDesktop.h"
#include "testFixedPoint.h"

void setUp() {}
void tearDown() {}

int main() {
    UNITY_BEGIN();

    runTestCommunication();
    runTestSensorFusion();
    runTestTimer();
    runTestFixedPoint();

    return UNITY_END();
}