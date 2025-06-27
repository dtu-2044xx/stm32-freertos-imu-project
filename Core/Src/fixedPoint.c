#include "fixedPoint.h"
#include <stdint.h>
#include <stdio.h>

/// Prints a signed 20.12 fixed point number
void printFix(int32_t i) {
    // Handle negative numbers
    if ((i & 0x80000000) != 0) {
        printf("-");
        i = ~i + 1;
    }
    
    // Print a maximum of 3 decimal digits to avoid overflow
    printf("%d.%03d", i >> 12, 1000 * (uint32_t)(i & 0xFFF) >> 12);
}

float convertFixedPointToFloat(int32_t n) {
    return ((float) n) / ((float)(1 << FIX12_SHIFT));
}