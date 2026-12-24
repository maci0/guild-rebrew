extern float d3_DefaultParticleColor[4];

float d3_ClampNormalizeFloat(float x);

/* ADDRESS: GOLD 0x005dbd70 */
/* ADDRESS: GOLDDE 0x005dbc20 */
/* ADDRESS: GOLDDETL 0x005c9b10 */
float gm_GetNormalizedWeatherStrength(void)
{
	return d3_ClampNormalizeFloat(d3_DefaultParticleColor[3]);
}
