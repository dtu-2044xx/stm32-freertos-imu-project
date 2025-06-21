#ifndef _DETECTPLATFORM_H_
#define _DETECTPLATFORM_H_

#define PLATFORM_UNKNOWN    0
#define PLATFORM_STM32      1
#define PLATFORM_WINDOWS    2
#define PLATFORM_LINUX      3
#define PLATFORM_APPLE      4

#if defined(_WIN32) || defined(_WIN64)
    #define TARGET_PLATFORM PLATFORM_WINDOWS
#elif defined(__linux__)
    #define TARGET_PLATFORM PLATFORM_LINUX
#elif defined(__APPLE__)
    #define TARGET_PLATFORM PLATFORM_APPLE
#else
    #define TARGET_PLATFORM PLATFORM_UNKNOWN

#endif

#endif /* _DETECTPLATFORM_H_ */
