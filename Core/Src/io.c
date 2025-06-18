#include "io.h"
#include <stdio.h>

int _write(int file, char *ptr, int len) {
    HAL_UART_Transmit(&huart2, (uint8_t*) ptr, len, HAL_MAX_DELAY);
    return len;
}

void AGWhoAmITest() {
	uint8_t agDeviceId = 0;
	HAL_StatusTypeDef status;

	status = HAL_I2C_IsDeviceReady(&hi2c1, (AG_I2C_ADDR << 1), 2, 100);
	if (status == HAL_OK) {
		printf("AG found at 0x%X\r\n", AG_I2C_ADDR);

		status = HAL_I2C_Mem_Read(&hi2c1, (AG_I2C_ADDR << 1), WHO_AM_I_REG, 1, &agDeviceId, 1, HAL_MAX_DELAY);

		if (status == HAL_OK) {
			printf("Received WHO-AM-I value: 0x%X\r\n", agDeviceId);
			printf("Expected WHO-AM-I value: 0x%X\r\n", WHO_AM_I_AG_VAL);
			if (agDeviceId == WHO_AM_I_AG_VAL) {
				printf("The values match\r\n");
			} else {
				printf("The values DO NOT match\r\n");
			}
		} else {
			printf("Could not read from the WHO_AM_I register\r\n");
		}
	} else {
		printf("AG not found, likely a wiring issue\r\n");
	}
}

void LSM9DS1Init() {
	HAL_StatusTypeDef status;
	uint8_t regVal;

	// Configure Gyro with ODR = 119Hz and FS = +/- 245 dps
	regVal = 0x40;
	status = HAL_I2C_Mem_Write(&hi2c1, (AG_I2C_ADDR << 1), CTRL_REG1_G, 1, &regVal, 1, HAL_MAX_DELAY);
	if (status == HAL_OK) {
		// Configure Accel with ODR = 119Hz and FS = +/- 2g
		status = HAL_I2C_Mem_Write(&hi2c1, (AG_I2C_ADDR << 1), CTRL_REG6_XL, 1, &regVal, 1, HAL_MAX_DELAY);
		if (status == HAL_OK) {
			// Configure interrupt signal
			regVal = 0x04;
			status = HAL_I2C_Mem_Write(&hi2c1, (AG_I2C_ADDR << 1), CTRL_REG8, 1, &regVal, 1, HAL_MAX_DELAY);
			if (status == HAL_OK) {
				// Enable Gyro Data-Ready interrupt on pin INT1
				regVal = 0x02;
				status = HAL_I2C_Mem_Write(&hi2c1, (AG_I2C_ADDR << 1), INT1_CTRL, 1, &regVal, 1, HAL_MAX_DELAY);
				if (status == HAL_OK) {
					// FIFO config
					regVal = 0x00;
					status = HAL_I2C_Mem_Write(&hi2c1, (AG_I2C_ADDR << 1), CTRL_REG9, 1, &regVal, 1, HAL_MAX_DELAY);
					if (status == HAL_OK) {
						printf("LSM9DS1 successfully configured\r\n");
					} else {
						printf("Could not enable FIFO\r\n");
					}
				} else {
					printf("Could not configure gyro interrupt\r\n");
				}
			} else {
				printf("Could not configure interrupt signal\r\n");
			}
		} else {
			printf("Could not configure Accel\r\n");
		}
	} else {
		printf("Could not configure Gyro\r\n");
	}
}

HAL_StatusTypeDef ReadGyro(int16_t *gx, int16_t *gy, int16_t *gz) {
	HAL_StatusTypeDef status;
	uint8_t buf[6];

	status = HAL_I2C_Mem_Read(&hi2c1, (AG_I2C_ADDR << 1), OUT_X_L_G, 1, buf, 6, HAL_MAX_DELAY);
	if (status == HAL_OK) {
		*gx = (int16_t)((buf[1] << 8) | buf[0]);
		*gy = (int16_t)((buf[3] << 8) | buf[2]);
		*gz = (int16_t)((buf[5] << 8) | buf[4]);
	}
	return status;
}
