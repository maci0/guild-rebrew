
/* Offset of the start, target and current alpha in a layer */
#ifdef REBREW_GOLD
#define SKY_ALPHA 0x24
#define flt_0_0 0.0f
#else
#define SKY_ALPHA 0x28
extern float flt_0_0;
#endif

/* ADDRESS: GOLDTL 0x00459980 */
/* ADDRESS: GOLDDETL 0x0044f140 */
/* ADDRESS: GOLDDE 0x0045d9a0 */
void d3_SetSkyLayerTransition(void* skyCtx, void* layer, char value, float scale)
{
	unsigned char* p;
	int zero;
	zero = 0;
	if ((int) skyCtx == zero || (int) layer == zero) {
		return;
	}
	p = layer;
	if (scale != flt_0_0) {
		p[SKY_ALPHA] = p[SKY_ALPHA + 2];
		p[SKY_ALPHA + 1] = value;
		*(int*) (p + 0xc) = zero;
		*(float*) (p + 0x10) = 1.0f / scale;
	}
	else {
		*(float*) (p + 0xc) = 1.0f;
		*(int*) (p + 0x10) = zero;
		p[SKY_ALPHA] = p[SKY_ALPHA + 2];
		p[SKY_ALPHA + 1] = p[SKY_ALPHA + 2];
	}
}
