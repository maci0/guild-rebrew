#ifndef D3_FLOAT_TO_INT_H
#define D3_FLOAT_TO_INT_H

#ifdef NOASM
#include <math.h>
#endif

/* Stores a float as an integer, rounded by the current FPU mode (to nearest).
 * A cast would truncate through _ftol. The original inlines these three
 * instructions with both arguments on the stack, next to _ftol calls in the
 * same functions (docs/handwritten-asm.md). Clobbers edx. */
__inline static void d3_FloatToInt(int* out, float value)
{
#ifdef NOASM
	double base = floor(value);
	double fraction = value - base;

	*out = (int) base;
	if (fraction > 0.5 || (fraction == 0.5 && (*out & 1))) {
		++*out;
	}
#else
	/* clang-format off */
	__asm {
		fld value               ; st0 = value
		mov edx, out            ; edx = destination
		fistp dword ptr [edx]   ; store rounded, pop
	}
	/* clang-format on */
#endif
}

#endif
