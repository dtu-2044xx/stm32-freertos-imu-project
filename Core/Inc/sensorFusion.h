#ifndef _SENSOR_FUSION_
#define _SENSOR_FUSION_

/// @brief Data from the sensor in fixed point
struct sensorData {
    int32_t gyroscopeX,  gyroscopeY,  gyroscopeZ,  accelerometerX,  accelerometerY,  accelerometerZ,  magnemometerX,  magnemometerY,  magnemometerZ;
};
/// @brief Data and result of the Mahony Algorithm in fixed point
struct mahonyData {
    int32_t q0, q1, q2, q3; // quaternion of sensor frame relative to auxiliary frame
    int32_t integralFBx,  integralFBy, integralFBz; // integral error terms scaled by Ki
};

void mahony(struct sensorData sensorData, struct mahonyData* mahonyData);
void printSensorData(struct sensorData sensorData);
void printQuaternion(struct mahonyData mahonyData);
int32_t invSqrt(int32_t a);
int32_t sqrtApproximation(int32_t a);

#endif /* _SENSOR_FUSION_ */
