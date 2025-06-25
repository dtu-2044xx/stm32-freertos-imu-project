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

/// @brief Initialize the sensorData using the sensorReading after scaling it and considering the calibration value
/// @param sensorData A pointer to the sensorData to initialize it in 20.12 fixed point
/// @param sensorReading A sensorReading in 16.16 fixed point
void scaleAndCalibrateSensorReading(struct sensorData* sensorData, sensorReading_t sensorReading) {
    sensorData->gyroscopeX = (sensorReading.gx * GYRO_SENSITIVITY_FIXED - calibration.x) / DEG_TO_RAD >> FIX16_TO_12_SHIFT;
    sensorData->gyroscopeY = (sensorReading.gy * GYRO_SENSITIVITY_FIXED - calibration.y) / DEG_TO_RAD >> FIX16_TO_12_SHIFT;
    sensorData->gyroscopeZ = (sensorReading.gz * GYRO_SENSITIVITY_FIXED - calibration.z) / DEG_TO_RAD >> FIX16_TO_12_SHIFT;

    sensorData->accelerometerX = sensorReading.ax * ACCEL_SENSITIVITY_FIXED >> FIX16_TO_12_SHIFT;
    sensorData->accelerometerY = sensorReading.ay * ACCEL_SENSITIVITY_FIXED >> FIX16_TO_12_SHIFT;
    sensorData->accelerometerZ = sensorReading.az * ACCEL_SENSITIVITY_FIXED >> FIX16_TO_12_SHIFT;

    sensorData->magnetometerX = 0;
    sensorData->magnetometerY = 0;
    sensorData->magnetometerZ = 0;
}
