extern float flt_0_0;
extern float flt_0_1;
#if defined(REBREW_GOLD)
#define ART_ZERO flt_0_0
#define ART_ADD flt_0_1
#define ART_MUL (*(float*) 0x5eb9fc)
#else
extern float flt_0_0;
extern float g_6628bc;
extern float g_6628cc;
extern float g_662da8;
extern float g_662a3c;
extern float g_662b28;
#define ART_ZERO flt_0_0
#define ART_ADD g_662a3c
#define ART_MUL g_662b28
#endif

/* ADDRESS: GOLD 0x004eef50 */
/* ADDRESS: GOLDTL 0x004f0eb0 */
/* ADDRESS: GOLDDE 0x004dd120 */
float __cdecl gm_CalcArtilleryVolleyCost(int level, int percent, int count)
{
	float step;
	float sum;
	int k;
	int pc;
	float percent_term;

	if (level < 4 && level > 0) {
		/* in range */
	} else if (level >= 4) {
		level = 4;
	} else {
		level = 0;
	}
	k = level + 1;
	if (percent < 100 && percent > 0) {
		pc = percent;
	} else if (percent >= 100) {
		pc = 100;
	} else {
		pc = 0;
	}
	percent_term = pc * 0.25f + 25.0f;
	if (count < 3 && count > 1) {
		/* in range */
	} else if (count >= 3) {
		count = 3;
	} else {
		count = 1;
	}
	step = k * percent_term;
	step = step * ART_MUL + ART_ADD;
	sum = ART_ZERO;
	while (count-- > 0) {
		sum += step;
		step *= 0.5f;
	}
	return sum;
}
