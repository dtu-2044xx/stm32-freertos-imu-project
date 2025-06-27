#ifndef _SENSOR_FUSION_
#define _SENSOR_FUSION_

#include <stdint.h>

#define sampleFrequency 119

struct sensorData {
    int32_t gyroscopeX,  gyroscopeY,  gyroscopeZ,  accelerometerX,  accelerometerY,  accelerometerZ,  magnetometerX,  magnetometerY,  magnetometerZ;
};

struct mahonyData {
    int32_t w, x, y, z; // quaternion of sensor frame relative to auxiliary frame
    int32_t integralFBx,  integralFBy, integralFBz; // integral error terms scaled by Ki
};

void mahony(struct sensorData sensorData, struct mahonyData* mahonyData);
void printSensorData(struct sensorData sensorData);
void printQuaternion(struct mahonyData mahonyData);
int32_t sqrtApproximation(int32_t a);

#endif /* _SENSOR_FUSION_ */
