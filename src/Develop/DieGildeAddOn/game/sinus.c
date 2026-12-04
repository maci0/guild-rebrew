#include <math.h>

extern int evt_NativeMathResultBits;

/* ADDRESS: GOLDTL 0x0040c3b0 */
float __cdecl sinus(float* value)
{
	float result;

	result = sin(*value);
	evt_NativeMathResultBits = *(int*) (&result);
	return result;
}
