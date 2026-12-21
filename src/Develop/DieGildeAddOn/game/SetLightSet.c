void d3_BlendSceneLightingPreset(int, float, float, int);

/* ADDRESS: GOLDDETL 0x0040e350 */
/* ADDRESS: GOLDDE 0x0040e640 */
int SetLightSet(int* a1)
{
	d3_BlendSceneLightingPreset(a1[0], 1.0f, 1.0f, 0);
	return 1;
}
