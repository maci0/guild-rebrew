#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern float flt_60_0;

/* ADDRESS: GOLDTL 0x005ea460 */
/* ADDRESS: GOLDDE 0x005caf80 */
float __cdecl d3_ClampNormalizeFloat(float x)
{
	return MAX(MIN(x, flt_60_0), 0.0f) / flt_60_0;
}
