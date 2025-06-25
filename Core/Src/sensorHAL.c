#include "stdio.h"
#include "sensorHal.h"

static I2C_HandleTypeDef *hi2c1;

static HAL_StatusTypeDef readSensor(uint8_t reg, int16_t *x, int16_t *y, int16_t *z);

void initSensor(void *hi2c1Value) {
    hi2c1 = (I2C_HandleTypeDef*) hi2c1Value;
	AGWhoAmITest();
    LSM9DS1Init();
}

void LSM9DS1Init() {
	HAL_StatusTypeDef status;
	uint8_t regVal;
    
	// Configure Gyro with ODR = 119Hz and FS = +/- 500 dps
	regVal = 0x48;
	regVal &= 0b00011111;
	regVal |= 0b01100000;
	status = HAL_I2C_Mem_Write(hi2c1, (AG_I2C_ADDR << 1), CTRL_REG1_G, 1, &regVal, 1, HAL_MAX_DELAY);
	if (status != HAL_OK) {
		printf("Could not configure Gyro\r\n");
		return;
	}
	// Configure Accel with ODR = 119Hz and FS = +/- 2g
	status = HAL_I2C_Mem_Write(hi2c1, (AG_I2C_ADDR << 1), CTRL_REG6_XL, 1, &regVal, 1, HAL_MAX_DELAY);
	if (status != HAL_OK) {
		printf("Could not configure Accel\r\n");
		return;
	}
	// Configure interrupt signal
	regVal = 0x04;
	status = HAL_I2C_Mem_Write(hi2c1, (AG_I2C_ADDR << 1), CTRL_REG8, 1, &regVal, 1, HAL_MAX_DELAY);
	if (status != HAL_OK) {
		printf("Could not configure interrupt signal\r\n");
		return;
	}
	// Enable Gyro Data-Ready interrupt on pin INT1
	regVal = 0x02;
	status = HAL_I2C_Mem_Write(hi2c1, (AG_I2C_ADDR << 1), INT1_CTRL, 1, &regVal, 1, HAL_MAX_DELAY);
	if (status != HAL_OK) {
		printf("Could not configure gyro interrupt\r\n");
		return;
	}
	// FIFO config
	regVal = 0x00;
	status = HAL_I2C_Mem_Write(hi2c1, (AG_I2C_ADDR << 1), CTRL_REG9, 1, &regVal, 1, HAL_MAX_DELAY);
	if (status != HAL_OK) {
		printf("Could not enable FIFO\r\n");
		return;
	}
	printf("LSM9DS1 successfully configured\r\n");
}

void AGWhoAmITest() {
	uint8_t agDeviceId = 0;
	HAL_StatusTypeDef status;

	status = HAL_I2C_IsDeviceReady(hi2c1, (AG_I2C_ADDR << 1), 2, 100);
	if (status != HAL_OK) {
		printf("AG not found, likely a wiring issue\r\n");
		return;
	}
	printf("AG found at 0x%X\r\n", AG_I2C_ADDR);

	status = HAL_I2C_Mem_Read(hi2c1, (AG_I2C_ADDR << 1), WHO_AM_I_REG, 1, &agDeviceId, 1, HAL_MAX_DELAY);
	if (status != HAL_OK) {
		printf("Could not read from the WHO_AM_I register\r\n");
		return;
	}
	printf("Received WHO-AM-I value: 0x%X\r\n", agDeviceId);
	printf("Expected WHO-AM-I value: 0x%X\r\n", WHO_AM_I_AG_VAL);
	
	if (agDeviceId == WHO_AM_I_AG_VAL) printf("The values match\r\n");
	else printf("The values DO NOT match\r\n");
}

/// Clear interrupt flag from the sensor by performing a read. This is useful in cases where a sample has been made before a task has started.
void clearInterruptFlag() {
	uint8_t buf[1];
	HAL_I2C_Mem_Read(hi2c1, (AG_I2C_ADDR << 1), OUT_X_L_G, 1, buf, 1, HAL_MAX_DELAY);
}

static HAL_StatusTypeDef readSensor(uint8_t reg, int16_t *x, int16_t *y, int16_t *z) {
	HAL_StatusTypeDef status;
	uint8_t buf[6];

	status = HAL_I2C_Mem_Read(hi2c1, (AG_I2C_ADDR << 1), reg, 1, buf, 6, HAL_MAX_DELAY);
	if (status == HAL_OK) {
		*x = (int16_t)((buf[1] << 8) | buf[0]);
		*y = (int16_t)((buf[3] << 8) | buf[2]);
		*z = (int16_t)((buf[5] << 8) | buf[4]);
	}
	return status;
}

void readGyro(sensorReading_t *sr) {
	int16_t x, y, z;
	readSensor(OUT_X_L_G, &x, &y, &z);
	sr->gx = (int32_t) x;
	sr->gy = (int32_t) y;
	sr->gz = (int32_t) z;
}

void readAccel(sensorReading_t *sr) {
	int16_t x, y, z;
	readSensor(OUT_X_L_A, &x, &y, &z);
	sr->ax = (int32_t) x;
	sr->ay = (int32_t) y;
	sr->az = (int32_t) z;
}

void turnOffSensor() {
	HAL_StatusTypeDef status;
	uint8_t regVal = 0x00;
    
	// Turn off Gyro
	status = HAL_I2C_Mem_Write(hi2c1, (AG_I2C_ADDR << 1), CTRL_REG1_G, 1, &regVal, 1, HAL_MAX_DELAY);
	if (status != HAL_OK) {
		printf("Could not turn off Gyro\r\n");
		return;
	}
	// Turn off Accelerometer
	status = HAL_I2C_Mem_Write(hi2c1, (AG_I2C_ADDR << 1), CTRL_REG6_XL, 1, &regVal, 1, HAL_MAX_DELAY);
	if (status != HAL_OK) {
		printf("Could not turn off Accel\r\n");
		return;
	}
}