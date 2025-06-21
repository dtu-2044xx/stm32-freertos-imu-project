#include "serial.h"
#include "stm32f3xx_hal.h"
#include <stddef.h>

SerialHandle_t serialOpen(const char* port, uint32_t baudRate) {return NULL;}
void serialClose(SerialHandle_t handle) {}

uint8_t serialWrite(SerialHandle_t handle, uint8_t* buffer, size_t bytesToWrite) {
	if (handle == NULL) return 1;

	UART_HandleTypeDef* uartHandle = (UART_HandleTypeDef*) handle;
	HAL_StatusTypeDef status = HAL_UART_Transmit(uartHandle, buffer, bytesToWrite, HAL_MAX_DELAY);
	
	if (status == HAL_OK) return 0;
	else return 2;
}

int serialRead(SerialHandle_t handle, uint8_t* buffer, size_t bytesToRead, uint32_t timeoutMS) {
	if (handle == NULL) return 1;
	
	UART_HandleTypeDef* uartHandle = (UART_HandleTypeDef*) handle;
	HAL_StatusTypeDef status = HAL_UART_Receive(uartHandle, buffer, bytesToRead, timeoutMS);

	if (status == HAL_OK) return bytesToRead;

	// Timeout reached or an error occured
	return 2;
}