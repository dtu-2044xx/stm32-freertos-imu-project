#include "sensorAPI.h"

static sensorCalibration_t calibration = {0, 0, 0};

void setUpSensor(void* handle) {
    initSensor((handle));
}

void powerDownSensor() {
    turnOffSensor();
}

void getGyroSample(sensorReading_t* sr) {
    readGyro(sr);
}

void getAccelSample(sensorReading_t* sr) {
    readAccel(sr);
}

void resetSensorInterrupt() {
    clearInterruptFlag();
}

void setCalibration(int32_t x, int32_t y, int32_t z) {
	calibration.x = x;
	calibration.y = y;
	calibration.z = z;
}

void scaleAndCalibrateSensorReading(sensorReading_t* sensorReading) {
    sensorReading->gx = (sensorReading->gx * GYRO_SENSITIVITY_FIXED - calibration.x) / DEG_TO_RAD;
    sensorReading->gy = (sensorReading->gy * GYRO_SENSITIVITY_FIXED - calibration.y) / DEG_TO_RAD;
    sensorReading->gz = (sensorReading->gz * GYRO_SENSITIVITY_FIXED - calibration.z) / DEG_TO_RAD;

    sensorReading->ax *= ACCEL_SENSITIVITY_FIXED;
    sensorReading->ay *= ACCEL_SENSITIVITY_FIXED;
    sensorReading->az *= ACCEL_SENSITIVITY_FIXED;
}
