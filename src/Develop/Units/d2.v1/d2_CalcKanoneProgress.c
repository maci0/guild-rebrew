static const float flt_neg_twelfth_pi = -0.2617994f;
static const float flt_quarter_pi = 0.7853982f;

/* Position of the cannon pitch between its limits, 0 to 1. */

/* ADDRESS: GOLD 0x00580070 */
/* ADDRESS: GOLDTL 0x005886f0 */
/* ADDRESS: GOLDDETL 0x0056e3b0 */
/* ADDRESS: GOLDDE 0x0057fdb0 */
float d2_CalcKanoneProgress(float* a)
{
	return (a[4] - flt_neg_twelfth_pi) / (flt_quarter_pi - flt_neg_twelfth_pi);
}
