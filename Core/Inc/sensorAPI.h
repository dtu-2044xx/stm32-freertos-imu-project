#ifndef _SENSOR_API_
#define _SENSOR_API_

#include <stdint.h>
#include "sensorHal.h"

#define GYRO_SENSITIVITY_FIXED  1147
#define ACCEL_SENSITIVITY_FIXED  48
#define DEG_TO_RAD 57

void setUpSensor(void* handle);
void powerDownSensor();
void getGyroSample(sensorReading_t* sr);
void getAccelSample(sensorReading_t* sr);
void resetSensorInterrupt();
void setCalibration(int32_t x, int32_t y, int32_t z);
void scaleAndCalibrateSensorReading(sensorReading_t* sensorReading);

#endif // _SENSOR_API_
