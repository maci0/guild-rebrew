#if defined(REBREW_GOLD)

void __cdecl d3_ClampNormalizeFloat(int value);

#else


extern float g_6ad634;

float __cdecl d3_ClampNormalizeFloat(float x);

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x005dbd70 */
void __cdecl gm_GetNormalizedWeatherStrength(void)
{
    extern int g_0062de6c;
    d3_ClampNormalizeFloat(g_0062de6c);
}

#else
/* ADDRESS: GOLDDE 0x005c9b10 */
float __cdecl gm_GetNormalizedWeatherStrength(void)
{
	return d3_ClampNormalizeFloat(g_6ad634);
}

#endif
