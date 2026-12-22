typedef struct D2_PIXEL_SURFACE {
	char pad0[0x10];
	int pitch;
	unsigned char bpp;
	char pad15[0x1c - 0x15];
	char* bits;
	char pad20[0x24 - 0x20];
	int x0;
	int y0;
	int x1;
	int y1;
} D2_PIXEL_SURFACE;
/* SIZE 0x3c */

typedef struct Surf {
	char pad0[0x10];
	int pitch;
	unsigned char bpp;
	char pad15[0x1c - 0x15];
	char* bits;
	char pad20[0x2c - 0x20];
	int x0;
	int y0;
	int x1;
	int y1;
} Surf;
/* SIZE 0x3c */

#if defined(REBREW_GOLD)
int d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
#else
short d2_PackColorForPixelFormat(unsigned char r, unsigned char g, unsigned char b);
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x004799d0 */
/* ADDRESS: GOLDDE 0x004799e0 */
int d2_WriteSurfacePixel(int x, int y, unsigned char r, unsigned char g, unsigned char b, D2_PIXEL_SURFACE* s)
{
	int c;
	unsigned char n;

	if (s == 0 || x < s->x0 || x >= s->x1 || y < s->y0 || y >= s->y1) {
		return 0;
	}
	n = s->bpp >> 3;
	c = d2_PackColorForPixelFormat(r, g, b);
	switch (s->bpp) {
	case 8:
		s->bits[s->pitch * y + x] = (r + g + b) / 3;
		break;
	case 15:
	case 16:
		((short*) s->bits)[s->pitch * y + x] = c;
		break;
	case 24:
		s->bits[s->pitch * y + x * n] = r;
		s->bits[s->pitch * y + x * n + 1] = g;
		s->bits[s->pitch * y + x * n + 2] = b;
		break;
	case 32:
		((int*) s->bits)[s->pitch * y + x] = c;
		break;
	}
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x00476b10 */
/* ADDRESS: GOLDDETL 0x00468ce0 */
int d2_WriteSurfacePixel(int x, int y, unsigned char r, unsigned char g, unsigned char b, Surf* s)
{
	short c;
	char* p;

	if (s == 0 || x < s->x0 || x >= s->x1 || y < s->y0 || y >= s->y1) {
		return 0;
	}
	c = d2_PackColorForPixelFormat(r, g, b);
	switch (s->bpp) {
	case 8:
		s->bits[s->pitch * y + x] = (r + g + b) / 3;
		break;
	case 15:
	case 16:
		((short*) s->bits)[s->pitch * y + x] = c;
		break;
	case 24:
		p = s->bits + (s->pitch * y + x) * 3;
		p[0] = r;
		p[1] = g;
		p[2] = b;
		break;
	case 32:
		p = s->bits + (s->pitch * y + x) * 4;
		p[3] = 0xff;
		p[2] = r;
		p[1] = g;
		p[0] = b;
		break;
	}
	return 1;
}
#endif
