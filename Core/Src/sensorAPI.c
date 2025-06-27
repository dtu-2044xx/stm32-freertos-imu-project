#include "sensorAPI.h"
#include "fixedPoint.h"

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
    sensorReading->gx = (sensorReading->gx << FIX12_SHIFT) / GYRO_SENSITIVITY / DEG_TO_RAD - calibration.x;
    sensorReading->gy = (sensorReading->gy << FIX12_SHIFT) / GYRO_SENSITIVITY / DEG_TO_RAD - calibration.y;
    sensorReading->gz = (sensorReading->gz << FIX12_SHIFT) / GYRO_SENSITIVITY / DEG_TO_RAD - calibration.z;

    sensorReading->ax = (sensorReading->ax << FIX12_SHIFT) / ACCEL_SENSITIVITY;
    sensorReading->ay = (sensorReading->ay << FIX12_SHIFT) / ACCEL_SENSITIVITY;
    sensorReading->az = (sensorReading->az << FIX12_SHIFT) / ACCEL_SENSITIVITY;
}
