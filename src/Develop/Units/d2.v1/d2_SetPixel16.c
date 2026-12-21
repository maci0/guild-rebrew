typedef struct {
	char pad0[0x4];
	int width;
	int height;
	char padc[0x4];
	int pitch;
	char pad14[0x8];
	short* pixels;
#if defined(REBREW_GOLD)
	char pad20[0x4];
#else
	char pad20[0xc];
#endif
	int clip_left;
	int clip_top;
	int clip_right;
	int clip_bottom;
} D2_GFX_SURFACE;
/* SIZE 0x3c */

/* ADDRESS: GOLD 0x00479b80 */
/* ADDRESS: GOLDTL 0x00476ca0 */
/* ADDRESS: GOLDDE 0x00479b90 */
int d2_SetPixel16(int x, int y, short value, D2_GFX_SURFACE* img)
{
	if (x >= 0 && x < img->width && y >= 0 && y < img->height && x >= img->clip_left && x < img->clip_right &&
		y >= img->clip_top && y < img->clip_bottom) {
		img->pixels[img->pitch * y + x] = value;
		return 1;
	}
	return 0;
}
