#include "io.h"
#include "main.h"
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
