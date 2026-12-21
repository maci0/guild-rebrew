extern float flt_0_0;

/* ADDRESS: GOLDDETL 0x004f8b40 */
/* ADDRESS: GOLDDE 0x0050a970 */
int gm_CalcEscortCost(int v, int mode)
{
	int r;

	r = 0;
	if (v > flt_0_0) {
		if (v < 32000) {
			v = 32000;
		}
		else if (v > 256000) {
			v = 256000;
		}
	}
	if (mode == 1) {
		r = (v * 0.05f);
	}
	else if (mode == 2) {
		r = (v * 0.1f);
	}
	else if (mode == 3) {
		r = (v * 0.15f);
	}
	return (r + 0.5);
}
