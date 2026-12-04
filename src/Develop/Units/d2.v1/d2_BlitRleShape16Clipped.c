#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_RenderSurfaceWidth;
void __cdecl d2_BlitRleShape16Clipped(int x, int y, int dstBase, void* shape)
{
	int pitch;
	int rowStep;
	unsigned short sh;
	int clipTop;
	int curY;
	int over;
	int rows;
	unsigned int* src;
	unsigned int* dst;
	unsigned int spans;
	unsigned int cnt;

	*(int*) 0xf8a108 = x;
	*(int*) 0xf8a10c = y;
	*(int*) 0xf8a110 = x;
	sh = ((unsigned short*) shape)[5];
	if (y + (int) sh <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	pitch = d2_RenderSurfaceWidth;
	rowStep = ((pitch & ~0xffff) | ((unsigned short) ((short) pitch - ((short*) shape)[3]))) * 2;
	*(int*) 0xf8a114 = rowStep;
	*(unsigned int*) 0xf8a118 = sh;
	*(int*) 0x5feee0 = 0x32;
	clipTop = *(int*) 0x6f045c - y;
	curY = y;
	if (clipTop >= 1) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
		*(unsigned int*) 0xf8a118 = (unsigned int) sh - (unsigned int) clipTop;
		curY = *(int*) 0x6f045c;
	}
	over = (y + (int) ((short*) shape)[5]) - *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
		if (*(int*) 0xf8a118 < 1) {
			return;
		}
	}
	rows = *(int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	dst = (unsigned int*) (dstBase + x * 2 + pitch * 2 * curY);
	*(unsigned short*) 0x6f044c = ((unsigned short*) shape)[3];
	*(unsigned short*) 0x6f044e = sh;
	src = (unsigned int*) ((char*) shape + *(int*) 0x5feee0);
	if (((char*) shape)[0xd] != 2) {
		while (rows != 0) {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				*(int*) 0xf8a108 += (int) (src[0] >> 1);
				cnt = src[1];
				src += 2;
				for (; cnt != 0; cnt--) {
					if (*(int*) 0xf8a108 > d2_ClipLeft && *(int*) 0xf8a108 < d2_ClipRight) {
						*(unsigned short*) dst = *(unsigned short*) src;
					}
					dst = (unsigned int*) ((char*) dst + 2);
					src = (unsigned int*) ((char*) src + 2);
					(*(int*) 0xf8a108)++;
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + rowStep);
			*(int*) 0xf8a108 = *(int*) 0xf8a110;
			rows--;
		}
	} else {
		while (rows != 0) {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				cnt = src[1];
				*(int*) 0xf8a108 += (int) (src[0] >> 1);
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & shp_HalfPixelMask16);
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						if (*(int*) 0xf8a108 > d2_ClipLeft && *(int*) 0xf8a108 < d2_ClipRight) {
							*dst = *dst >> 1 & *(unsigned int*) 0xf8a640;
						}
						dst++;
						(*(int*) 0xf8a108)++;
					}
				}
				src = (unsigned int*) ((char*) src + (unsigned int) (*(unsigned short*) &src[1]) * 2 + 8);
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			*(int*) 0xf8a108 = *(int*) 0xf8a110;
			rows--;
		}
	}
}
