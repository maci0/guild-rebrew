extern float flt_0_0;

/* ADDRESS: GOLDDETL 0x0044f100 */
/* ADDRESS: GOLDDE 0x0045d960 */
void d3_SetSkyLayerScrollSpeed(char* skyCtx, char* output, float value)
{
	if (skyCtx != 0 && output != 0) {
		if (value != flt_0_0) {
			*(float*) (output + 8) = value * -0.000001f;
		}
		else {
			*(int*) (output + 8) = 0;
		}
	}
}
