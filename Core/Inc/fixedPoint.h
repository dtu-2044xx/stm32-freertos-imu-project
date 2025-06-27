#ifndef _FIXED_POINT_
#define _FIXED_POINT_

#include <stdint.h>

#define FIX12_SHIFT 12
#define FIX12_MULT(a, b) ( (a)*(b) >> FIX12_SHIFT )
#define FIX12_DIV(a, b) ( ((a) << FIX12_SHIFT) / (b) )

void printFix(int32_t i);
float convertFixedPointToFloat(int32_t n);

#endif	// _FIXED_POINT_
