#include "sensorAPI.h"
#include "communication.h"
#include "fixedPoint.h"
#include "sensorFusion.h"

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