#ifndef _SENSOR_API_
#define _SENSOR_API_

#include <stdint.h>
#include "sensorHal.h"
#include "sensorFusion.h"

#define GYRO_SENSITIVITY_FIXED  1147
#define ACCEL_SENSITIVITY_FIXED  48

typedef struct {
	osMessageQueueId_t messageQueueID;
    osSemaphoreId_t semaphoreID;
} calibrateSensorArguments_t;

typedef struct {
    osSemaphoreId_t calibrationSemaphoreID;
    osMessageQueueId_t sensorReadingQueueID;
    osMessageQueueId_t transmitterQueueID;
    osMutexId_t quatMutex;
    struct mahonyData quat;
} computeQuaternionsArguments_t;

void setCalibration(int32_t x, int32_t y, int32_t z);
void scaleAndCalibrateSensorReading(sensorReading_t* sensorReading);
void calibrateSensor(calibrateSensorArguments_t* arguments);
void computeQuaternions(computeQuaternionsArguments_t* arguments);

#endif // _SENSOR_API_
