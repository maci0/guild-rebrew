extern float flt_0_0;

float ahm_GetEssenceValue(char* entity, int which);

/* ADDRESS: GOLDDETL 0x004d9280 */
/* ADDRESS: GOLDDE 0x004eb0b0 */
float ahm_ConsumeEssenceCapacity(char* entity, int which, int* cap)
{
	float v;
	float d;
	int n;
	int m;

	v = ahm_GetEssenceValue(entity, which);
	if (v < flt_0_0 || v >= 1.0f) {
		return flt_0_0;
	}
	d = 1.0f - v;
	n = (14400.0f * d);
	m = *cap < n ? *cap : n;
	*cap = m;
	return d * ((float) m / n);
}
