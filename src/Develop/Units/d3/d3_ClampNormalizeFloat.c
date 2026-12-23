#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

static const float flt_60_0 = 60.0f;

/* ADDRESS: GOLDTL 0x005ea460 */
/* ADDRESS: GOLDDETL 0x005caf80 */
/* ADDRESS: GOLDDE 0x005dd090 */
float d3_ClampNormalizeFloat(float x)
{
	return MAX(MIN(x, flt_60_0), 0.0f) / flt_60_0;
}
