/* ADDRESS: GOLDTL 0x0045c250 */
/* ADDRESS: GOLDDE 0x0045fdd0 */
int d3_LerpRangeInt(float a, float b, float c, float d)
{
	float t;

	if (a > b) {
		t = a;
		a = b;
		b = t;
	}
	return ((b - a) / c * d + a + 0.5);
}

#if defined(REBREW_GOLD)

unsigned int d2_PackColorForPixelFormat(unsigned int r, unsigned int g, unsigned int b);
void* m_alloc(int, char*);

/* ADDRESS: GOLDDE 0x0045fe10 */
unsigned char d3_AddPaletteColor(unsigned char r, unsigned char g, unsigned char b, int* entry)
{
	unsigned int idx;
	unsigned int used;
	unsigned char* rgb;
	unsigned int level;
	unsigned short* lut;
	float blueValue;
	float greenValue;
	float redValue;

	idx = 0;
	used = 0x100 - (unsigned int) entry[0xc1];
	if (0 < (unsigned) used) {
		rgb = (unsigned char*) entry + 5;
		while (idx < used) {
			if (rgb[-1] == r && rgb[0] == g && rgb[1] == b) {
				break;
			}
			idx++;
			rgb += 3;
		}
	}
	if (idx == used) {
		((unsigned short*) entry[0])[0x3f00 + idx] = d2_PackColorForPixelFormat(r, g, b);
		lut = (unsigned short*) entry[0] + idx;
		((unsigned char*) entry)[idx * 3 + 5] = g;
		((unsigned char*) entry)[idx * 3 + 4] = r;
		((unsigned char*) entry)[idx * 3 + 6] = b;
		greenValue = g;
		blueValue = b;
		redValue = r;
		for (level = 0; level < 0x3f; level++) {
			lut[level * 0x100] = d2_PackColorForPixelFormat(
				d3_LerpRangeInt(0.0f, redValue, 62.0f, level),
				d3_LerpRangeInt(0.0f, greenValue, 62.0f, level),
				d3_LerpRangeInt(0.0f, blueValue, 62.0f, level)
			);
		}
		entry[0xc1]--;
	}
	return idx;
}

/* ADDRESS: GOLDDE 0x0045ff70 */
unsigned int d3_AllocateTexturePalette(unsigned char* colors, unsigned int colorCount, unsigned char* remap)
{
	unsigned int palCount;
	unsigned int i;
	unsigned int c;
	unsigned int j;
	unsigned int used;
	int matches;
	int* entry;
	unsigned char* palBase;
	unsigned char* rgb;
	unsigned char* src;
	unsigned char* palPtr;
	unsigned char cr;

	palCount = *(unsigned int*) 0xfb91b0;
	entry = 0;
	if (palCount > 0) {
		palBase = *(unsigned char**) 0xfb91a4;
		if (colorCount > *(unsigned int*) (palBase + palCount * 0x308 + 0x304)) {
			if (palCount == *(unsigned int*) 0xfb9078) {
				return 0;
			}
		}
		i = 0;
		palPtr = palBase + 0x304;
		while (1) {
			matches = 0;
			if (colorCount > 0) {
				used = 0x100 - *(unsigned int*) palPtr;
				src = colors;
				c = colorCount;
				while (1) {
					if (used > 0) {
						rgb = palPtr - 0x2ff;
						j = used;
						while (1) {
							cr = src[0];
							if (rgb[-1] == cr && rgb[0] == src[1] && rgb[1] == src[2]) {
								matches++;
							}
							rgb += 3;
							if (--j == 0) {
								break;
							}
						}
					}
					src += 3;
					if (--c == 0) {
						break;
					}
				}
			}
			palCount = *(unsigned int*) 0xfb91b0;
			if (colorCount - (unsigned int) matches <= *(unsigned int*) palPtr) {
				entry = (int*) (*(unsigned char**) 0xfb91a4 + i * 0x308);
				break;
			}
			i++;
			palPtr += 0x308;
			if (i < palCount) {
				continue;
			}
			break;
		}
	}
	if (entry == 0) {
		*(int*) (*(unsigned char**) 0xfb91a4 + *(unsigned int*) 0xfb91b0 * 0x308) =
			(int) m_alloc(0x8200, "d3_ts:HiColTab");
		*(unsigned int*) (*(unsigned char**) 0xfb91a4 + *(unsigned int*) 0xfb91b0 * 0x308 + 0x304) = 0x100;
		entry = (int*) (*(unsigned char**) 0xfb91a4 + *(unsigned int*) 0xfb91b0 * 0x308);
		if (colorCount < 0x100) {
			d3_AddPaletteColor(0, 0, 0, entry);
		}
		(*(unsigned int*) 0xfb91b0)++;
	}
	src = colors + 1;
	c = 0;
	while (c < colorCount) {
		cr = src[1];
		remap[c] = d3_AddPaletteColor(src[-1], src[0], cr, entry);
		src += 3;
		c++;
	}
	return entry[0];
}

#endif
