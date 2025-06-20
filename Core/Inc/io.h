#ifndef _IO_H_
#define _IO_H_

#include "main.h"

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

typedef struct{
	int32_t gx,gy,gz,ax,ay,az;
}sensorReading_t;

typedef struct{
    int32_t x,y,z;
}sensorCalibration_t;

void AGWhoAmITest(I2C_HandleTypeDef *hi2c1);
void LSM9DS1Init(I2C_HandleTypeDef *hi2c1);
void clearInterruptFlag(I2C_HandleTypeDef *hi2c);
void readGyro(I2C_HandleTypeDef *hi2c1, sensorReading_t *sr);
void readAccel(I2C_HandleTypeDef *hi2c1, sensorReading_t *sr);
void printReadings(sensorReading_t sr);
void setUpSensor(I2C_HandleTypeDef *hi2c1);
void setCalibration(int32_t x, int32_t y, int32_t z);

#endif /* _IO_H_ */
