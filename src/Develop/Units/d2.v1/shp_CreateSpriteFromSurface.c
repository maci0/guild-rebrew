/* SIZE 0x20 */
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct {
	int p0;
	int row_stride;
	char p8[0xc];
	unsigned char bpp;
	char p15[7];
	int source_pixels;
} Surf;

/* SIZE 0xe */
typedef struct {
	char p0[0xc];
	char kind;
	char mode;
} Img;

Img* shp_GrabBit24(int, int, int, int, int, int, int);
Img* d2_GrabBit8(int, int, int, int, int, int, int);
Img* shp_GrabBit24NoRS(int, int, int, int, int, int, int);
Img* shp_GrabBit16(int, int, int, int, int, int, int);

/* ADDRESS: GOLDTL 0x004788b0 */
Img* shp_CreateSpriteFromSurface(int originX, int originY, int width, int height, Surf* surface, int mode, char alpha)
{
	Img* imageResult;
	int kind;

	imageResult = 0;
	if (alpha) {
		switch (surface->bpp) {
		case 0x18:
			imageResult =
				shp_GrabBit24(originX, originY, width, height, surface->source_pixels, mode, surface->row_stride);
			kind = 2;
			break;
		case 0x10:
			imageResult = (Img*) shp_EncodeSpriteBlock(
				originX,
				originY,
				width,
				height,
				surface->source_pixels,
				mode,
				surface->row_stride
			);
			kind = 1;
			break;
		case 8:
			imageResult =
				d2_GrabBit8(originX, originY, width, height, surface->source_pixels, mode, surface->row_stride);
			kind = 0;
			break;
		default:
			break;
		}
	}
	else {
		switch (surface->bpp) {
		case 0x18:
			imageResult =
				shp_GrabBit24NoRS(originX, originY, width, height, surface->source_pixels, mode, surface->row_stride);
			kind = 2;
			break;
		case 0x10:
			imageResult =
				shp_GrabBit16(originX, originY, width, height, surface->source_pixels, mode, surface->row_stride);
			kind = 1;
			break;
		default:
			break;
		}
	}
	if (imageResult != 0) {
		imageResult->kind = kind;
		imageResult->mode = mode;
	}
	return imageResult;
}
