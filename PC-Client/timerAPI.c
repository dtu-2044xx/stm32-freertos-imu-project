#include "timerAPI.h"
#include "detectPlatform.h"

#if TARGET_PLATFORM == PLATFORM_WINDOWS
#include <windows.h>
#else
#include <time.h>
#include <unistd.h>
#endif

static uint64_t startTimeNS = 0;

static uint64_t getMonotonicNS() {
    #if TARGET_PLATFORM == PLATFORM_WINDOWS
        // Use the high-performance counter for Windows
        LARGE_INTEGER freq, count;
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&count);
        // Convert counter ticks to nanoseconds
        return (uint64_t)(count.QuadPart * 1e9 / freq.QuadPart);
    #else
        // Use the POSIX standard monotonic clock for Linux/macOS
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        return ((uint64_t)ts.tv_sec * 1000000000) + ts.tv_nsec;
    #endif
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
    #if TARGET_PLATFORM == PLATFORM_WINDOWS
        Sleep(ms);
    #else
        // usleep expects microseconds, so conversion is done by multiplying by 1000
        usleep(ms * 1000);
    #endif
}