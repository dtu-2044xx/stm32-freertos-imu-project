#include "serialAPI.h"
#include "stm32f3xx_hal.h"
#include <stddef.h>

static UART_HandleTypeDef *uartHandle;
static uint8_t uartRxByte;

uint8_t serialOpen(SerialHandle_t* handle, const char* port, uint32_t baudRate) {
	uartHandle = (UART_HandleTypeDef*) handle;
	// Tell the UART peripheral that the Nucleo is ready for the next byte
  	HAL_UART_Receive_IT(uartHandle, &uartRxByte, 1);
	return 0;
}

uint8_t serialWrite(uint8_t* buffer, size_t bytesToWrite) {
	HAL_StatusTypeDef status = HAL_UART_Transmit(uartHandle, buffer, bytesToWrite, HAL_MAX_DELAY);
	
	if (status == HAL_OK) return 0;
	else return 2;
}

int serialRead(uint8_t* buffer, size_t bytesToRead, uint32_t timeoutMS) {
	*buffer = uartRxByte;
	HAL_UART_Receive_IT(uartHandle, &uartRxByte, 1);
	return 1;
}