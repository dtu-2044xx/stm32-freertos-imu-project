#include "timer.h"
#include "stm32f3xx_hal.h"
#include "cmsis_os.h"

void initTimer() {}

uint32_t getTimerMS() {
	return HAL_GetTick();
}

void sleepFor(uint32_t ms) {
	osDelay(ms);
}
