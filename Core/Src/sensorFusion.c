#include <stdint.h>
#include <stdio.h>
#include "sensorFusion.h"
#include "fixedPoint.h"

#define sampleFrequency 119

/// @brief Modifies the provided mahonyData using the Mahony algorithm on the sensorData and the existing mahonyData
/// @param sensorData Data from the sensor in fixed point
/// @param mahonyData Result of the previous run of the Mahony Algorithm in fixed point
void mahony(struct sensorData sensorData, struct mahonyData* mahonyData) {
    int32_t twoKp = (1 << FIX12_SHIFT)/5; // 2 * proportional gain (Kp)
    volatile int32_t twoKi = 0;       // 2 * integral gain (Ki)
    int32_t gyroscopeX = sensorData.gyroscopeX;
    int32_t gyroscopeY = sensorData.gyroscopeY;
    int32_t gyroscopeZ = sensorData.gyroscopeZ;
    int32_t accelerometerX = sensorData.accelerometerX;
    int32_t accelerometerY = sensorData.accelerometerY;
    int32_t accelerometerZ = sensorData.accelerometerZ;
    int32_t magnemometerX = sensorData.magnemometerX;
    int32_t magnemometerY = sensorData.magnemometerY;
    int32_t magnemometerZ = sensorData.magnemometerZ;
    uint8_t useMagnemometer = magnemometerX || magnemometerY || magnemometerZ;
    uint32_t useAccelerometer = accelerometerX || accelerometerY || accelerometerZ;

    int32_t one = 1 << FIX12_SHIFT;
    int32_t recipNorm;
    if (useAccelerometer) {
        // Normalize accelerometer measurement
        recipNorm = sqrtApproximation(FIX12_MULT(accelerometerX, accelerometerX) + FIX12_MULT(accelerometerY, accelerometerY) + FIX12_MULT(accelerometerZ, accelerometerZ));
        accelerometerX = FIX12_DIV(accelerometerX, recipNorm);
        accelerometerY = FIX12_DIV(accelerometerY, recipNorm);
        accelerometerZ = FIX12_DIV(accelerometerZ, recipNorm);     
        
        // Normalize magnetometer measurement
        if (useMagnemometer) {
        recipNorm = sqrtApproximation(FIX12_MULT(magnemometerX, magnemometerX) + FIX12_MULT(magnemometerY, magnemometerY) + FIX12_MULT(magnemometerZ, magnemometerZ));
        magnemometerX = FIX12_DIV(magnemometerX, recipNorm);
        magnemometerY = FIX12_DIV(magnemometerY, recipNorm);
        magnemometerZ = FIX12_DIV(magnemometerZ, recipNorm);   
        }

        // Auxiliary variables to avoid repeated arithmetic
        const int32_t q0q0 = FIX12_MULT(mahonyData->q0, mahonyData->q0);
        const int32_t q0q1 = FIX12_MULT(mahonyData->q0, mahonyData->q1);
        const int32_t q0q2 = FIX12_MULT(mahonyData->q0, mahonyData->q2);
        const int32_t q0q3 = FIX12_MULT(mahonyData->q0, mahonyData->q3);
        const int32_t q1q1 = FIX12_MULT(mahonyData->q1, mahonyData->q1);
        const int32_t q1q2 = FIX12_MULT(mahonyData->q1, mahonyData->q2);
        const int32_t q1q3 = FIX12_MULT(mahonyData->q1, mahonyData->q3);
        const int32_t q2q2 = FIX12_MULT(mahonyData->q2, mahonyData->q2);
        const int32_t q2q3 = FIX12_MULT(mahonyData->q2, mahonyData->q3);
        const int32_t q3q3 = FIX12_MULT(mahonyData->q3, mahonyData->q3);   

        // Reference direction of Earth's magnetic field
        int32_t zeroPointFive = 1 << (FIX12_SHIFT - 1);
        int32_t bx, bz;
        if (useMagnemometer) {
            int32_t hx = 2 * (FIX12_MULT(magnemometerX, zeroPointFive - q2q2 - q3q3) + FIX12_MULT(magnemometerY, q1q2 - q0q3) + FIX12_MULT(magnemometerZ, q1q3 + q0q2));
            int32_t hy = 2 * (FIX12_MULT(magnemometerX, q1q2 + q0q3) + FIX12_MULT(magnemometerY, zeroPointFive - q1q1 - q3q3) + FIX12_MULT(magnemometerZ, q2q3 - q0q1));
            bx = sqrtApproximation(FIX12_MULT(hx, hx) + FIX12_MULT(hy, hy));
            bz = 2 * (FIX12_MULT(magnemometerX, q1q3 - q0q2) + FIX12_MULT(magnemometerY, q2q3 + q0q1) + FIX12_MULT(magnemometerZ, zeroPointFive - q1q1 - q2q2));
        }

        // Estimated direction of gravity and magnetic field
        int32_t halfvx = q1q3 - q0q2;
        int32_t halfvy = q0q1 + q2q3;
        int32_t halfvz = q0q0 - zeroPointFive + q3q3;
        int32_t halfwx, halfwy, halfwz;
        if (useMagnemometer) {
            halfwx = FIX12_MULT(bx, zeroPointFive - q2q2 - q3q3) + FIX12_MULT(bz, q1q3 - q0q2);
            halfwy = FIX12_MULT(bx, q1q2 - q0q3) + FIX12_MULT(bz, q0q1 + q2q3);
            halfwz = FIX12_MULT(bx, q0q2 + q1q3) + FIX12_MULT(bz, zeroPointFive - q1q1 - q2q2);  
        }

        // Error is sum of cross product between estimated direction and measured direction of field vectors
        int32_t halfex = FIX12_MULT(accelerometerY, halfvz) - FIX12_MULT(accelerometerZ, halfvy);
        int32_t halfey = FIX12_MULT(accelerometerZ, halfvx) - FIX12_MULT(accelerometerX, halfvz);
        int32_t halfez = FIX12_MULT(accelerometerX, halfvy) - FIX12_MULT(accelerometerY, halfvx);
        if (useMagnemometer) {
            halfex += FIX12_MULT(magnemometerY, halfwz) - FIX12_MULT(magnemometerZ, halfwy);
            halfey += FIX12_MULT(magnemometerZ, halfwx) - FIX12_MULT(magnemometerX, halfwz);
            halfez += FIX12_MULT(magnemometerX, halfwy) - FIX12_MULT(magnemometerY, halfwx);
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
    int32_t qa = mahonyData->q0;
    int32_t qb = mahonyData->q1;
    int32_t qc = mahonyData->q2;
    mahonyData->q0 += -FIX12_MULT(qb, gyroscopeX) - FIX12_MULT(qc, gyroscopeY) - FIX12_MULT(mahonyData->q3, gyroscopeZ);
    mahonyData->q1 += FIX12_MULT(qa, gyroscopeX) + FIX12_MULT(qc, gyroscopeZ) - FIX12_MULT(mahonyData->q3, gyroscopeY);
    mahonyData->q2 += FIX12_MULT(qa, gyroscopeY) - FIX12_MULT(qb, gyroscopeZ) + FIX12_MULT(mahonyData->q3, gyroscopeX);
    mahonyData->q3 += FIX12_MULT(qa, gyroscopeZ) + FIX12_MULT(qb, gyroscopeY) - FIX12_MULT(qc, gyroscopeX); 

    // Normalize quaternion
    recipNorm = sqrtApproximation(FIX12_MULT(mahonyData->q0, mahonyData->q0) + FIX12_MULT(mahonyData->q1, mahonyData->q1) + FIX12_MULT(mahonyData->q2, mahonyData->q2) + FIX12_MULT(mahonyData->q3, mahonyData->q3));
    mahonyData->q0 = FIX12_DIV(mahonyData->q0, recipNorm);
    mahonyData->q1 = FIX12_DIV(mahonyData->q1, recipNorm);
    mahonyData->q2 = FIX12_DIV(mahonyData->q2, recipNorm);
    mahonyData->q3 = FIX12_DIV(mahonyData->q3, recipNorm);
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
    printf("q0 (%d): ", mahonyData.q0); printFix2012(mahonyData.q0);
    printf("    q1 (%d): ", mahonyData.q1); printFix2012(mahonyData.q1);
    printf("    q2 (%d): ", mahonyData.q2); printFix2012(mahonyData.q2);
    printf("    q3 (%d): ", mahonyData.q3); printFix2012(mahonyData.q3);
    printf("\n\r");
}

/// @brief Returns the inverse square root of a fixed point number
/// @param a A fixed point number
/// @return 1/sqrt(a)
int32_t invSqrt(int32_t a) {
    return FIX12_DIV(1 << FIX12_SHIFT, sqrtApproximation(a));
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
