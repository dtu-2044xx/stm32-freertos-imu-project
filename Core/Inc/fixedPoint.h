#ifndef _FIXED_POINT_
#define _FIXED_POINT_
#include <stdint.h>

#define FIX16_SHIFT 16
#define FIX12_SHIFT 12
#define FIX16_TO_12_SHIFT ( FIX16_SHIFT - FIX12_SHIFT )
#define FIX12_MULT(a, b) ( (a)*(b) >> FIX12_SHIFT )
#define FIX12_DIV(a, b) ( ((a) << FIX12_SHIFT) / (b) )

#define DEG_TO_RAD (57)

void printFix2012(int32_t i);
float convert2012ToFloat(int32_t n);

#endif	// _FIXED_POINT_
