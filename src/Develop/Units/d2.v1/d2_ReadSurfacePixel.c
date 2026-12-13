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

#if defined(REBREW_GOLD)
void d3_UnpackSurfaceRgb(int color, unsigned char* red, unsigned char* green, unsigned char* blue);
#endif

/* ADDRESS: GOLD 0x004798e0 */
/* ADDRESS: GOLDTL 0x00476a50 */
/* ADDRESS: GOLDDE 0x00468c20 */
void d2_ReadSurfacePixel(int x, int y, Surf* s, unsigned char* dst)
{
	char* b;
	Surf* p;
	int off;
	int n;
	int v;
	unsigned char c0, c1, c2;

	p = s;
	v = p->bpp;
	n = v >> 3;
	switch (v) {
	case 15:
	case 16:
#if defined(REBREW_GOLD)
		off = s->pitch * y + x;
		d3_UnpackSurfaceRgb(((unsigned short*) s->bits)[off], &c0, &c1, &c2);
#else
		c0 = y;
		c1 = y;
		c2 = y;
#endif
		break;
	case 24:
		off = s->pitch * y + x;
		off *= n;
		b = s->bits + off;
		c0 = b[0];
		c1 = b[1];
		c2 = b[2];

		break;
	case 32:
		off = s->pitch * y + x;
		b = s->bits + off * 4;
#if defined(REBREW_GOLD)
		c0 = b[0];
		c1 = b[4];
		c2 = b[8];
#else
		c0 = b[2];
		c1 = b[1];
		c2 = b[0];
#endif

		break;
	default:
		c0 = y;
#if defined(REBREW_GOLD)
		c1 = x;
		c2 = (unsigned long) s;
#else
		c1 = y;
		c2 = y;
#endif
		break;
	}
	dst[0] = c0;
	dst[1] = c1;
	dst[2] = c2;
}
