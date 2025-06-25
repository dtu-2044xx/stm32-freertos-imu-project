#include <stdint.h>
#include <stdio.h>
#include "sensorFusion.h"
#include "fixedPoint.h"

#define sampleFrequency 119

/// @brief Modifies the provided mahonyData using the Mahony algorithm on the sensorData and the existing mahonyData
/// @param sensorData Data from the sensor in 20.12 fixed point
/// @param mahonyData Result of the previous run of the Mahony Algorithm in 20.12 fixed point
void mahony(struct sensorData sensorData, struct mahonyData* mahonyData) {
    int32_t twoKp = (1 << FIX12_SHIFT) / 5; // 2 * proportional gain (Kp)
    volatile int32_t twoKi = 0;             // 2 * integral gain (Ki)
    int32_t gyroscopeX = sensorData.gyroscopeX;
    int32_t gyroscopeY = sensorData.gyroscopeY;
    int32_t gyroscopeZ = sensorData.gyroscopeZ;
    int32_t accelerometerX = sensorData.accelerometerX;
    int32_t accelerometerY = sensorData.accelerometerY;
    int32_t accelerometerZ = sensorData.accelerometerZ;
    int32_t magnetometerX = sensorData.magnetometerX;
    int32_t magnetometerY = sensorData.magnetometerY;
    int32_t magnetometerZ = sensorData.magnetometerZ;
    uint32_t useMagnetometer = magnetometerX || magnetometerY || magnetometerZ;
    uint32_t useAccelerometer = accelerometerX || accelerometerY || accelerometerZ;

    int32_t length;
    if (useAccelerometer) {
        // Normalize accelerometer measurement
        length = sqrtApproximation(FIX12_MULT(accelerometerX, accelerometerX) + FIX12_MULT(accelerometerY, accelerometerY) + FIX12_MULT(accelerometerZ, accelerometerZ));
        accelerometerX = FIX12_DIV(accelerometerX, length);
        accelerometerY = FIX12_DIV(accelerometerY, length);
        accelerometerZ = FIX12_DIV(accelerometerZ, length);     
        
        // Normalize magnetometer measurement
        if (useMagnetometer) {
            length = sqrtApproximation(FIX12_MULT(magnetometerX, magnetometerX) + FIX12_MULT(magnetometerY, magnetometerY) + FIX12_MULT(magnetometerZ, magnetometerZ));
            magnetometerX = FIX12_DIV(magnetometerX, length);
            magnetometerY = FIX12_DIV(magnetometerY, length);
            magnetometerZ = FIX12_DIV(magnetometerZ, length);   
        }

        // Auxiliary variables to avoid repeated arithmetic
        const int32_t ww = FIX12_MULT(mahonyData->w, mahonyData->w);
        const int32_t wx = FIX12_MULT(mahonyData->w, mahonyData->x);
        const int32_t wy = FIX12_MULT(mahonyData->w, mahonyData->y);
        const int32_t wz = FIX12_MULT(mahonyData->w, mahonyData->z);
        const int32_t xx = FIX12_MULT(mahonyData->x, mahonyData->x);
        const int32_t xy = FIX12_MULT(mahonyData->x, mahonyData->y);
        const int32_t xz = FIX12_MULT(mahonyData->x, mahonyData->z);
        const int32_t yy = FIX12_MULT(mahonyData->y, mahonyData->y);
        const int32_t yz = FIX12_MULT(mahonyData->y, mahonyData->z);
        const int32_t zz = FIX12_MULT(mahonyData->z, mahonyData->z);   

        // Reference direction of Earth's magnetic field
        int32_t zeroPointFive = 1 << (FIX12_SHIFT - 1);
        int32_t bx, bz;
        if (useMagnetometer) {
            int32_t hx = 2 * (FIX12_MULT(magnetometerX, zeroPointFive - yy - zz) + FIX12_MULT(magnetometerY, xy - wz) + FIX12_MULT(magnetometerZ, xz + wy));
            int32_t hy = 2 * (FIX12_MULT(magnetometerX, xy + wz) + FIX12_MULT(magnetometerY, zeroPointFive - xx - zz) + FIX12_MULT(magnetometerZ, yz - wx));
            bx = sqrtApproximation(FIX12_MULT(hx, hx) + FIX12_MULT(hy, hy));
            bz = 2 * (FIX12_MULT(magnetometerX, xz - wy) + FIX12_MULT(magnetometerY, yz + wx) + FIX12_MULT(magnetometerZ, zeroPointFive - xx - yy));
        }

        // Estimated direction of gravity and magnetic field
        int32_t halfvx = xz - wy;
        int32_t halfvy = wx + yz;
        int32_t halfvz = ww - zeroPointFive + zz;
        int32_t halfwx, halfwy, halfwz;
        if (useMagnetometer) {
            halfwx = FIX12_MULT(bx, zeroPointFive - yy - zz) + FIX12_MULT(bz, xz - wy);
            halfwy = FIX12_MULT(bx, xy - wz) + FIX12_MULT(bz, wx + yz);
            halfwz = FIX12_MULT(bx, wy + xz) + FIX12_MULT(bz, zeroPointFive - xx - yy);  
        }

        // Error is sum of cross product between estimated direction and measured direction of field vectors
        int32_t halfex = FIX12_MULT(accelerometerY, halfvz) - FIX12_MULT(accelerometerZ, halfvy);
        int32_t halfey = FIX12_MULT(accelerometerZ, halfvx) - FIX12_MULT(accelerometerX, halfvz);
        int32_t halfez = FIX12_MULT(accelerometerX, halfvy) - FIX12_MULT(accelerometerY, halfvx);
        if (useMagnetometer) {
            halfex += FIX12_MULT(magnetometerY, halfwz) - FIX12_MULT(magnetometerZ, halfwy);
            halfey += FIX12_MULT(magnetometerZ, halfwx) - FIX12_MULT(magnetometerX, halfwz);
            halfez += FIX12_MULT(magnetometerX, halfwy) - FIX12_MULT(magnetometerY, halfwx);
        }

        // Compute and apply integral feedback if enabled
        if(twoKi > 0) {
            // integral error scaled by Ki
            mahonyData->integralFBx += FIX12_MULT(twoKi, halfex / sampleFrequency);
            mahonyData->integralFBy += FIX12_MULT(twoKi, halfey / sampleFrequency);
            mahonyData->integralFBz += FIX12_MULT(twoKi, halfez / sampleFrequency);
            
            // apply integral feedback
            gyroscopeX += mahonyData->integralFBx;
            gyroscopeY += mahonyData->integralFBy;
            gyroscopeZ += mahonyData->integralFBz;
        }
        else {
            // prevent integral windup
            mahonyData->integralFBx = 0;
            mahonyData->integralFBy = 0;
            mahonyData->integralFBz = 0;
        }

        // Apply proportional feedback
        gyroscopeX += FIX12_MULT(twoKp, halfex);
        gyroscopeY += FIX12_MULT(twoKp, halfey);
        gyroscopeZ += FIX12_MULT(twoKp, halfez);
    }
    // Integrate rate of change of quaternion
    gyroscopeX /= sampleFrequency * 2; // pre-multiply common factors
    gyroscopeY /= sampleFrequency * 2;
    gyroscopeZ /= sampleFrequency * 2;
    int32_t qa = mahonyData->w;
    int32_t qb = mahonyData->x;
    int32_t qc = mahonyData->y;
    mahonyData->w += -FIX12_MULT(qb, gyroscopeX) - FIX12_MULT(qc, gyroscopeY) - FIX12_MULT(mahonyData->z, gyroscopeZ);
    mahonyData->x += FIX12_MULT(qa, gyroscopeX) + FIX12_MULT(qc, gyroscopeZ) - FIX12_MULT(mahonyData->z, gyroscopeY);
    mahonyData->y += FIX12_MULT(qa, gyroscopeY) - FIX12_MULT(qb, gyroscopeZ) + FIX12_MULT(mahonyData->z, gyroscopeX);
    mahonyData->z += FIX12_MULT(qa, gyroscopeZ) + FIX12_MULT(qb, gyroscopeY) - FIX12_MULT(qc, gyroscopeX); 

    // Normalize quaternion
    length = sqrtApproximation(FIX12_MULT(mahonyData->w, mahonyData->w) + FIX12_MULT(mahonyData->x, mahonyData->x) + FIX12_MULT(mahonyData->y, mahonyData->y) + FIX12_MULT(mahonyData->z, mahonyData->z));
    mahonyData->w = FIX12_DIV(mahonyData->w, length);
    mahonyData->x = FIX12_DIV(mahonyData->x, length);
    mahonyData->y = FIX12_DIV(mahonyData->y, length);
    mahonyData->z = FIX12_DIV(mahonyData->z, length);
}

void printSensorData(struct sensorData sensorData) {
    printf("AccX (%d): ", sensorData.accelerometerX); printFix2012(sensorData.accelerometerX);
    printf("    AccY (%d): ", sensorData.accelerometerY); printFix2012(sensorData.accelerometerY);
    printf("    AccZ (%d): ", sensorData.accelerometerZ); printFix2012(sensorData.accelerometerZ);
    printf("\n\rGyroX (%d): ", sensorData.gyroscopeX); printFix2012(sensorData.gyroscopeX);
    printf("    GyroY (%d): ", sensorData.gyroscopeY); printFix2012(sensorData.gyroscopeY);
    printf("    GyroZ (%d): ", sensorData.gyroscopeZ); printFix2012(sensorData.gyroscopeZ);
    printf("\n\r");
}

void printQuaternion(struct mahonyData mahonyData) {
    printf("w (%d): ", mahonyData.w); printFix2012(mahonyData.w);
    printf("    x (%d): ", mahonyData.x); printFix2012(mahonyData.x);
    printf("    y (%d): ", mahonyData.y); printFix2012(mahonyData.y);
    printf("    z (%d): ", mahonyData.z); printFix2012(mahonyData.z);
    printf("\n\r");
}

/// @brief Returns an approximation of the square root of a fixed point number. Based upon https://en.wikipedia.org/wiki/Newton%27s_method#Use_of_Newton's_method_to_compute_square_roots
/// @param a A fixed point number
/// @return sqrt(a)
int32_t sqrtApproximation(int32_t a) {
    if (!a) return 0;
    int32_t x_n = 1 << FIX12_SHIFT;
    int32_t x_n_plus_one;
    // Run a maximal of 1000 iterations in case of repeating sequences due to fixed point precision
    for (short i = 0; i < 1000 && x_n != 0; i++) {
        int32_t div = FIX12_DIV(a, x_n);
        x_n_plus_one = (x_n + div) / 2;
        if (x_n_plus_one == x_n) break;
        x_n = x_n_plus_one;
    }
    return x_n;
}
