#ifndef _IO_H_
#define _IO_H_

#define AG_I2C_ADDR		0x6B
#define M_I2C_ADDR		0x1E

#define WHO_AM_I_REG	0x0F
#define WHO_AM_I_AG_VAL	0x68
#define WHO_AM_I_M_VAL	0x3D

void AGWhoAmITest();

#endif /* _IO_H_ */
