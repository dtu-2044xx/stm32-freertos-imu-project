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

void AGWhoAmITest();
void LSM9DS1Init();
HAL_StatusTypeDef ReadGyro(int16_t *gx, int16_t *gy, int16_t *gz);

#endif /* _IO_H_ */
