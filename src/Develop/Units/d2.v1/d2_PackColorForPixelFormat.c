

extern int d3_RenderPixelFormat;

/* ADDRESS: GOLDDE 0x00419760 */
unsigned int __cdecl d2_PackColorForPixelFormat(int r, int g, unsigned char b)
{
	unsigned int c;

	c = 0xffffffff;
	if (d3_RenderPixelFormat == 0x17) {
		c = (((r & 0xf8) << 5 | (g & 0xfc)) << 3) | (b >> 3);
	} else if (d3_RenderPixelFormat == 0x18) {
		c = (((r & 0xf8) << 5 | (g & 0xf8)) << 2) | (b >> 3);
	} else if (d3_RenderPixelFormat == 0x15) {
		c = ((((b << 8) | (unsigned char) g) << 8 | (r & 0xff)) << 8) | 0xff;
	} else if (d3_RenderPixelFormat == 0x16) {
		c = (((b << 8) | (unsigned char) g) << 8 | (r & 0xff)) << 8;
	}
	return c;
}
