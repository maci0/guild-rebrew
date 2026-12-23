/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
extern int dd_SurfacePitchPixels;
/* clang-format on */

/* ADDRESS: GOLD 0x00478bc0 */
/* ADDRESS: GOLDDE 0x00478bd0 */
void d2_CopyRgb24ToSurface16(
	int unused1,
	int unused2,
	unsigned int width,
	unsigned int height,
	const unsigned char* pixels,
	int unused6,
	int unused7,
	char* surface
)
{
	unsigned int x;
	unsigned int y;
	unsigned int color;

	for (y = 0; y < height; y++) {
		for (x = 0; x < width; x++) {
			color = ((unsigned int (*)(unsigned char, unsigned char, unsigned char)) d2_PackColorForPixelFormat)(
				pixels[y * width * 3 + x * 3],
				pixels[y * width * 3 + x * 3 + 1],
				pixels[y * width * 3 + x * 3 + 2]
			);
			((unsigned short*) *(char**) (surface + 0x1c))[y * *(int*) (surface + 0x10) + x] = color;
		}
	}
}

/* ADDRESS: GOLD 0x00478c40 */
/* ADDRESS: GOLDDE 0x00478c50 */
void d2_CopySurface16ToRgb24(
	int unused1,
	int unused2,
	unsigned int width,
	unsigned int height,
	const unsigned short* surface,
	int unused6,
	int unused7,
	unsigned char* pixels
)
{
	unsigned int x;
	unsigned int y;

	for (y = 0; y < height; y++) {
		for (x = 0; x < width; x++) {
			gfx_UnpackPixelRgb(
				surface[y * *(int*) &dd_SurfacePitchPixels + x],
				&pixels[y * width * 3 + x * 3],
				&pixels[y * width * 3 + x * 3 + 1],
				&pixels[y * width * 3 + x * 3 + 2]
			);
		}
	}
}
