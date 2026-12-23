static const float flt_quarter_pi = 0.7853982f;

/* Normalize cannon progress between the configured limits. */

/* d2_CalcKanoneProgress: (a[0x10] - c0) / (c1 - c0) where c0=VA_665F18 c1=VA_665F14. */

/* ADDRESS: GOLD 0x00580070 */
/* ADDRESS: GOLDTL 0x005886f0 */
/* ADDRESS: GOLDDETL 0x0056e3b0 */
/* ADDRESS: GOLDDE 0x0057fdb0 */
float d2_CalcKanoneProgress(float* a)
{
	return (a[4] - *(float*) ((char*) &flt_quarter_pi + 4)) /
		   (flt_quarter_pi - *(float*) ((char*) &flt_quarter_pi + 4));
}
