/* ADDRESS: GOLDTL 0x0045c250 */
int __cdecl d3_LerpRangeInt(float a, float b, float c, float d)
{
	float t;

	if (a > b) {
		t = a;
		a = b;
		b = t;
	}
	return (int) ((b - a) / c * d + a + 0.5);
}

#if defined(REBREW_GOLD)

unsigned int __cdecl d3_PackSurfaceRgb(unsigned int r, unsigned int g, unsigned int b);
void* __cdecl m_alloc(int, char*);

unsigned char __cdecl d3_AddPaletteColor(unsigned char r, unsigned char g, unsigned char b, int* entry)
{
	unsigned int idx;
	unsigned int used;
	unsigned char* rgb;
	unsigned int level;
	unsigned short* lut;
	int lr;
	int lg;
	int lb;

	used = 0x100 - (unsigned int) entry[0xc1];
	rgb = (unsigned char*) entry + 4;
	for (idx = 0; idx < used; idx++, rgb += 3) {
		if (rgb[0] == r && rgb[1] == g && rgb[2] == b) {
			break;
		}
	}
	if (idx == used) {
		lut = (unsigned short*) entry[0];
		lut[0x3f00 + idx] = (unsigned short) d3_PackSurfaceRgb(r, g, b);
		((unsigned char*) entry)[idx * 3 + 4] = r;
		((unsigned char*) entry)[idx * 3 + 5] = g;
		((unsigned char*) entry)[idx * 3 + 6] = b;
		for (level = 0; level < 0x3f; level++) {
			lb = d3_LerpRangeInt(0.0f, (float) b, 62.0f, (float) level);
			lg = d3_LerpRangeInt(0.0f, (float) g, 62.0f, (float) level);
			lr = d3_LerpRangeInt(0.0f, (float) r, 62.0f, (float) level);
			lut[level * 0x100 + idx] = (unsigned short) d3_PackSurfaceRgb((unsigned int) lr, (unsigned int) lg, (unsigned int) lb);
		}
		entry[0xc1]--;
	}
	return (unsigned char) idx;
}

unsigned int __cdecl d3_AllocateTexturePalette(unsigned char* colors, unsigned int colorCount, unsigned char* remap)
{
	unsigned int i;
	unsigned int c;
	unsigned int j;
	unsigned int used;
	int matches;
	int* entry;
	unsigned char* palBase;
	unsigned char* rgb;
	unsigned char* src;

	entry = 0;
	palBase = *(unsigned char**) 0xfb91a4;
	if (*(unsigned int*) 0xfb91b0 != 0) {
		if (*(unsigned int*) (palBase + *(unsigned int*) 0xfb91b0 * 0x308 + 0x304) < colorCount
		    && *(unsigned int*) 0xfb91b0 == *(unsigned int*) 0xfb9078) {
			return 0;
		}
		for (i = 0; i < *(unsigned int*) 0xfb91b0; i++) {
			matches = 0;
			used = 0x100 - *(unsigned int*) (palBase + i * 0x308 + 0x304);
			src = colors;
			for (c = 0; c < colorCount; c++, src += 3) {
				rgb = palBase + i * 0x308 + 4;
				for (j = 0; j < used; j++, rgb += 3) {
					if (rgb[0] == src[0] && rgb[1] == src[1] && rgb[2] == src[2]) {
						matches++;
					}
				}
			}
			if (colorCount - (unsigned int) matches <= *(unsigned int*) (palBase + i * 0x308 + 0x304)) {
				entry = (int*) (palBase + i * 0x308);
				break;
			}
		}
	}
	if (entry == 0) {
		entry = (int*) (palBase + *(unsigned int*) 0xfb91b0 * 0x308);
		entry[0] = (int) m_alloc(0x8200, "d3_ts:HiColTab");
		entry[0xc1] = 0x100;
		if (colorCount <= 0xff) {
			d3_AddPaletteColor(0, 0, 0, entry);
		}
		(*(unsigned int*) 0xfb91b0)++;
	}
	src = colors;
	for (c = 0; c < colorCount; c++, src += 3) {
		remap[c] = d3_AddPaletteColor(src[0], src[1], src[2], entry);
	}
	return (unsigned int) entry[0];
}

#endif
