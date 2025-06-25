#ifndef _TIMER_H_
#define _TIMER_H_

#include <stdint.h>

void initTimer();
uint32_t getTimerMS();
void sleepFor(uint32_t ms);

#endif /* _TIMER_H_ */