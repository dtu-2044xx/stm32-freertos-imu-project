#include "timerAPI.h"
#include <windows.h>

static uint64_t startTimeNS = 0;

static uint64_t getMonotonicNS() {
    // Use the high-performance counter from Windows
    LARGE_INTEGER freq, count;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&count);
    // Convert counter ticks to nanoseconds
    return (uint64_t)(count.QuadPart * 1e9 / freq.QuadPart);
}

void initTimer() {
    if (startTimeNS == 0) {
        startTimeNS = getMonotonicNS();
    }
}

uint32_t getTimerMS() {
    if (startTimeNS == 0) {
        initTimer();
    }

    uint64_t currentNS = getMonotonicNS();
    return (uint32_t) ((currentNS - startTimeNS) / 1000000);
}

void sleepFor(uint32_t ms) {
    Sleep(ms);
}