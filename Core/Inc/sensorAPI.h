#ifndef _SENSOR_API_
#define _SENSOR_API_

#include <stdint.h>
#include "sensorHal.h"
#include "sensorFusion.h"

#define GYRO_SENSITIVITY_FIXED  1147
#define ACCEL_SENSITIVITY_FIXED  48

void setCalibration(int32_t x, int32_t y, int32_t z);
void scaleAndCalibrateSensorReading(struct sensorData* sensorData, sensorReading_t sensorReading);

#endif // _SENSOR_API_
