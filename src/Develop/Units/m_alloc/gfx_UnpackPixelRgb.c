extern int d3_RenderPixelFormat;

/* Splits a pixel in the render surface format into 8-bit channels:
 * 0x17 RGB565, 0x18 X1R5G5B5, 0x15/0x16 32-bit with the channels in the top
 * three bytes. Other formats leave the outputs unchanged. */
/* ADDRESS: GOLDTL 0x0041bb70 */
/* ADDRESS: GOLDDETL 0x00419810 */
void gfx_UnpackPixelRgb(int pixel, char* out1, char* out2, char* out3)
{
	int format = d3_RenderPixelFormat;
	unsigned short bits;

	if (format == 0x17) {
		bits = (unsigned short) pixel;
		*out2 = (char) (((bits & 0x7e0) >> 5) << 2);
		*out3 = (char) ((bits & 0x1f) << 3);
		*out1 = (char) (((bits & 0xf800) >> 11) << 3);
	}
	else if (format == 0x18) {
		bits = (unsigned short) pixel;
		*out1 = (char) (((bits & 0x7c00) >> 10) << 3);
		*out2 = (char) (((bits & 0x3e0) >> 5) << 3);
		*out3 = (char) ((bits & 0x1f) << 3);
	}
	else if (format == 0x15 || format == 0x16) {
		*out3 = (char) ((unsigned int) pixel >> 24);
		*out2 = (char) ((unsigned int) pixel >> 16);
		*out1 = (char) ((unsigned int) pixel >> 8);
	}
}
