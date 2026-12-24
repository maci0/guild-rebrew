extern unsigned char* d3_Palettes;
extern unsigned int d3_PaletteCapacity;
extern unsigned int d3_PaletteCount;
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

unsigned int d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
void* m_alloc(int, char*);

/* ADDRESS: GOLDDE 0x0045fe10 */
unsigned char d3_AddPaletteColor(unsigned char r, unsigned char g, unsigned char b, int* entry)
{
	unsigned int idx;
	unsigned int used;
	unsigned char* rgb;
	unsigned int level;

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
		((unsigned char*) entry)[idx * 3 + 4] = r;
		((unsigned char*) entry)[idx * 3 + 5] = g;
		((unsigned char*) entry)[idx * 3 + 6] = b;
		for (level = 0; level < 0x3f; level++) {
			((unsigned short*) entry[0])[level * 0x100 + idx] = d2_PackColorForPixelFormat(
				d3_LerpRangeInt(0.0f, r, 62.0f, level),
				d3_LerpRangeInt(0.0f, g, 62.0f, level),
				d3_LerpRangeInt(0.0f, b, 62.0f, level)
			);
		}
		entry[0xc1]--;
	}
	return idx;
}

/* One texture palette: its 16-bit shade table, up to 256 colours and the number still free. */
typedef struct D3_PALETTE {
	unsigned short* shades;
	unsigned char rgb[256][3];
	unsigned int free;
} D3_PALETTE;

/* ADDRESS: GOLDDE 0x0045ff70 */
unsigned int d3_AllocateTexturePalette(unsigned char* colors, unsigned int colorCount, unsigned char* remap)
{
	unsigned int i;
	unsigned int c;
	unsigned int j;
	unsigned int matches;
	int* entry;

	entry = 0;
	if (d3_PaletteCount > 0) {
		if (colorCount > ((D3_PALETTE*) d3_Palettes)[d3_PaletteCount].free && d3_PaletteCount == d3_PaletteCapacity) {
			return 0;
		}
		for (i = 0; i < d3_PaletteCount; i++) {
			matches = 0;
			for (c = 0; c < colorCount; c++) {
				for (j = 0; j < 256 - ((D3_PALETTE*) d3_Palettes)[i].free; j++) {
					if (((D3_PALETTE*) d3_Palettes)[i].rgb[j][0] == colors[c * 3] &&
						((D3_PALETTE*) d3_Palettes)[i].rgb[j][1] == colors[c * 3 + 1] &&
						((D3_PALETTE*) d3_Palettes)[i].rgb[j][2] == colors[c * 3 + 2]) {
						matches++;
					}
				}
			}
			if (colorCount - matches <= ((D3_PALETTE*) d3_Palettes)[i].free) {
				entry = (int*) &((D3_PALETTE*) d3_Palettes)[i];
				break;
			}
		}
	}
	if (entry == 0) {
		((D3_PALETTE*) d3_Palettes)[d3_PaletteCount].shades = m_alloc(0x8200, "d3_ts:HiColTab");
		((D3_PALETTE*) d3_Palettes)[d3_PaletteCount].free = 256;
		entry = (int*) &((D3_PALETTE*) d3_Palettes)[d3_PaletteCount];
		if (colorCount < 256) {
			d3_AddPaletteColor(0, 0, 0, entry);
		}
		d3_PaletteCount++;
	}
	for (c = 0; c < colorCount; c++) {
		remap[c] = d3_AddPaletteColor(colors[c * 3], colors[c * 3 + 1], colors[c * 3 + 2], entry);
	}
	return entry[0];
}

#endif
