#ifndef _SENSOR_HAL_
#define _SENSOR_HAL_

#include <stdint.h>
#include "stm32f3xx_hal.h"

#define AG_I2C_ADDR		0x6B
#define M_I2C_ADDR		0x1E

#define WHO_AM_I_REG	0x0F
#define WHO_AM_I_AG_VAL	0x68
#define WHO_AM_I_M_VAL	0x3D

#define CTRL_REG1_G		0x10
#define CTRL_REG6_XL	0x20
#define INT1_CTRL		0x0C
#define CTRL_REG8		0x22
#define CTRL_REG9		0x23

#define OUT_X_L_G		0x18
#define OUT_X_L_A      0x28

/// @brief A sensor reading in 16.16 fixed point
typedef struct{
	int32_t gx, gy, gz, ax, ay, az;
} sensorReading_t;

/// @brief A sensor calibration struct in 16.16 fixed point
typedef struct{
    int32_t x, y, z;
} sensorCalibration_t;

void setUpSensor(I2C_HandleTypeDef *hi2c1Value);
void LSM9DS1Init();
void AGWhoAmITest();
void clearInterruptFlag();
void readGyro(sensorReading_t *sr);
void readAccel(sensorReading_t *sr);
void turnOffSensor();

#endif // _SENSOR_HAL_
