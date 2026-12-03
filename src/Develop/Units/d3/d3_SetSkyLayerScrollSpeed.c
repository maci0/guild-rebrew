


extern float flt_0_0;

/* ADDRESS: GOLDDE 0x0044f100 */
void __cdecl d3_SetSkyLayerScrollSpeed(char* skyCtx, char* output, float value)
{
	if (skyCtx != 0 && output != 0) {
		if (value != flt_0_0) {
			*(float*) (output + 8) = value * -0.000001f;
		} else {
			*(int*) (output + 8) = 0;
		}
	}
}

#if defined(REBREW_GOLD)
void __cdecl d3_SetSkyLayerFade(int owner, char* layer, char targetAlpha, float duration)
{
	if (owner == 0 || layer == 0) {
		return;
	}
	if (duration != 0.0f) {
		layer[0x24] = layer[0x26];
		*(int*) (layer + 0xc) = 0;
		layer[0x25] = targetAlpha;
		*(float*) (layer + 0x10) = 1.0f / duration;
		return;
	}
	layer[0x24] = layer[0x26];
	*(float*) (layer + 0xc) = 1.0f;
	*(int*) (layer + 0x10) = 0;
	layer[0x25] = layer[0x26];
}
#endif
