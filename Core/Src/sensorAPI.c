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

void calibrateSensor(calibrateSensorArguments_t* arguments) {
    sensorReading_t reading;
    int32_t x = 0, y = 0, z = 0;
    uint8_t q = 6;
    clearInterruptFlag();
    for (uint8_t i = 0; i < 1 << q; i++) {
        if (osMessageQueueGet(arguments->messageQueueID, &reading, NULL, osWaitForever) != osOK) {
            i--;
            continue;
        }
        x += reading.gx >> q;
        y += reading.gy >> q;
        z += reading.gz >> q;
    }
    setCalibration(x, y, z);
    osSemaphoreRelease(arguments->semaphoreID);
}

void computeQuaternions(computeQuaternionsArguments_t* arguments) {
    osSemaphoreAcquire(arguments->calibrationSemaphoreID, osWaitForever);
    osStatus_t status;
    sensorReading_t reading;
    struct mahonyData md = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0};
    for(;;) {
        status = osMessageQueueGet(arguments->sensorReadingQueueID, &reading, NULL, osWaitForever);
        if (status == osOK) {
            scaleAndCalibrateSensorReading(&reading);

            //printReadings(reading);
            struct sensorData sd = {
            .accelerometerX = reading.ax >> 4,
            .accelerometerY = reading.ay >> 4,
            .accelerometerZ = reading.az >> 4,
            .gyroscopeX = (reading.gx >> 4) / DEG_TO_RAD,
            .gyroscopeY = (reading.gy >> 4) / DEG_TO_RAD,
            .gyroscopeZ = (reading.gz >> 4) / DEG_TO_RAD,
            .magnemometerX = 0 >> 4,
            .magnemometerY = 0 >> 4,
            .magnemometerZ = 0 >> 4,
            };
            //printSensorData(sd);
            mahony(sd, &md);
            //printQuaternion(md);
            /*
            Message_t msg = {
                .type = QUATERNIONS_TYPE,
                .payload = {
                    .quaternions = {md.w, md.x, md.y, md.z},
                }
            };
            osMessageQueuePut(arguments->transmitterQueueID, &msg, 0, 0);
            */
           osMutexAcquire(arguments->quatMutex, osWaitForever);
           arguments->quat.w = md.w;
           arguments->quat.x = md.x;
           arguments->quat.y = md.y;
           arguments->quat.z = md.z;
           osMutexRelease(arguments->quatMutex);
        }
    }
}