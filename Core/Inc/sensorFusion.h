#ifndef _SENSOR_FUSION_
#define _SENSOR_FUSION_

#include <stdint.h>

/// @brief Data from the sensor in 20.12 fixed point
struct sensorData {
    int32_t gyroscopeX,  gyroscopeY,  gyroscopeZ,  accelerometerX,  accelerometerY,  accelerometerZ,  magnetometerX,  magnetometerY,  magnetometerZ;
};
/// @brief Data and result of the Mahony Algorithm in 20.12 fixed point
struct mahonyData {
    int32_t w, x, y, z; // quaternion of sensor frame relative to auxiliary frame
    int32_t integralFBx,  integralFBy, integralFBz; // integral error terms scaled by Ki
};

void mahony(struct sensorData sensorData, struct mahonyData* mahonyData);
void printSensorData(struct sensorData sensorData);
void printQuaternion(struct mahonyData mahonyData);
int32_t sqrtApproximation(int32_t a);

#endif /* _SENSOR_FUSION_ */
