#include "sensorAPI.h"

static sensorCalibration_t calibration = {0, 0, 0};

void setCalibration(int32_t x, int32_t y, int32_t z) {
	calibration.x = x;
	calibration.y = y;
	calibration.z = z;
}

void scaleAndCalibrateSensorReading(sensorReading_t* sensorReading) {
    sensorReading->gx = sensorReading->gx * GYRO_SENSITIVITY_FIXED - calibration.x;
    sensorReading->gy = sensorReading->gy * GYRO_SENSITIVITY_FIXED - calibration.y;
    sensorReading->gz = sensorReading->gz * GYRO_SENSITIVITY_FIXED - calibration.z;

    sensorReading->ax *= ACCEL_SENSITIVITY_FIXED;
    sensorReading->ay *= ACCEL_SENSITIVITY_FIXED;
    sensorReading->az *= ACCEL_SENSITIVITY_FIXED;
}

void calibrateSensor(calibrateSensorArguments_t* arguments) {
    sensorReading_t reading;
    int32_t x = 0, y = 0, z = 0;
    uint8_t q = 6;
    clearInterruptFlag();
    for (uint8_t i = 0; i < 1 << q; i++) {
        if (osMessageQueueGet((arguments->messageQueueID), &reading, NULL, osWaitForever) != osOK) {
            i--;
            continue;
        }
        x += reading.gx >> q;
        y += reading.gy >> q;
        z += reading.gz >> q;
    }
    setCalibration(x, y, z);
    osSemaphoreRelease((arguments->semaphoreID));
}