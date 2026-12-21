#if defined(REBREW_GOLD)

void d3_ClampNormalizeFloat(int value);

#else

extern float g_6ad634;

float d3_ClampNormalizeFloat(float x);

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005dbd70 */
/* ADDRESS: GOLDDE 0x005dbc20 */
void gm_GetNormalizedWeatherStrength(void)
{
	extern int g_0062de6c;
	d3_ClampNormalizeFloat(g_0062de6c);
}

#else
/* ADDRESS: GOLDDETL 0x005c9b10 */
float gm_GetNormalizedWeatherStrength(void)
{
	return d3_ClampNormalizeFloat(g_6ad634);
}

#endif
