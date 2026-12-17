#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_ClipTop;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;
void d2_BlitRleShape16Clipped(int x, int y, int dstBase, void* shape)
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
	unsigned short* sh16;
	unsigned char mode;
	unsigned int* mask;

	*(int*) 0xf8a108 = x;
	*(int*) 0xf8a10c = y;
	*(int*) 0xf8a110 = x;
	sh16 = (unsigned short*) shape;
	sh = sh16[5];
	clipTop = sh16[5];
	if (y + clipTop <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	pitch = d2_RenderSurfaceWidth;
	rowStep = ((short) (pitch - ((short*) shape)[3])) << 1;
	*(int*) 0xf8a114 = rowStep;
	*(unsigned int*) 0xf8a118 = sh;
	*(int*) 0x5feee0 = 0x32;
	clipTop = d2_ClipTop - y;
	curY = y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
		*(unsigned int*) 0xf8a118 = (unsigned int) sh - (unsigned int) clipTop;
		curY = d2_ClipTop;
	}
	over = y + sh16[5];
	over -= *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
		if (*(int*) 0xf8a118 <= 0) {
			return;
		}
	}
	over = pitch << 1;
	dst = (unsigned int*) (dstBase + x * 2);
	dst = (unsigned int*) ((char*) dst + over * (unsigned int) curY);
	rows = *(int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	*(unsigned short*) 0x6f044c = ((unsigned short*) shape)[3];
	*(unsigned short*) 0x6f044e = sh;
	src = (unsigned int*) ((char*) shape + *(int*) 0x5feee0);
	mode = ((unsigned char*) shape)[0xd];
	if (mode != 0) {
		if (mode == 1) {
			goto mode1;
		}
		else if (mode == 2) {
			goto mode2;
		}
		else if (mode == 3) {
			goto mode3;
		}
		else if (mode == 4) {
			goto mode4;
		}
		else if (mode == 5) {
			goto mode5;
		}
	}
	{
		do {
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
			} while (--spans != 0);
			dst = (unsigned int*) ((char*) dst + rowStep);
			*(int*) 0xf8a108 = *(int*) 0xf8a110;
		} while (--rows != 0);
	}
	return;
mode1:
	{
		mask = *(unsigned int**) 0x6f0460;
		do {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				*(int*) 0xf8a108 += (int) (src[0] >> 1);
				cnt = src[1];
				src += 2;
				for (; cnt != 0; cnt--) {
					if (*(int*) 0xf8a108 > d2_ClipLeft && *(int*) 0xf8a108 < d2_ClipRight) {
						*(unsigned short*) dst = ((unsigned short*) mask)[*(unsigned short*) dst];
					}
					(*(int*) 0xf8a108)++;
					dst = (unsigned int*) ((char*) dst + 2);
				}
				src = (unsigned int*) ((char*) src + (unsigned int) (*(unsigned short*) ((char*) src - 4)) * 2);
			} while (--spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			*(int*) 0xf8a108 = *(int*) 0xf8a110;
		} while (--rows != 0);
	}
	return;
mode2:
	{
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
	return;
mode3:
	{
		do {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				cnt = src[1];
				src += 2;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def) + *(unsigned short*) src;
						src = (unsigned int*) ((char*) src + 2);
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = (*dst >> 1 & 0x3defbdef) + *src;
						dst++;
						src++;
					}
				}
			} while (--spans != 0);
			dst = (unsigned int*) ((char*) dst + rowStep);
		} while (--rows != 0);
	}
	return;
mode4:
	{
		do {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				cnt = src[1];
				src += 2;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def) + *(unsigned short*) src;
						src = (unsigned int*) ((char*) src + 2);
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = (*dst >> 1 & 0x3defbdef) + *src;
						dst++;
						src++;
					}
				}
			} while (--spans != 0);
			dst = (unsigned int*) ((char*) dst + rowStep);
		} while (--rows != 0);
	}
	return;
mode5:
	{
		sh16 = (unsigned short*) *(int*) 0xf8a638;
		do {
			spans = *src++;
			do {
				dst = (unsigned int*) ((char*) dst + src[0]);
				*(int*) 0xf8a108 += (int) (src[0] >> 1);
				cnt = src[1];
				src += 2;
				for (; cnt != 0; cnt--) {
					if (*(int*) 0xf8a108 > d2_ClipLeft && *(int*) 0xf8a108 < d2_ClipRight) {
						*(unsigned short*) dst = *sh16;
					}
					(*(int*) 0xf8a108)++;
					dst = (unsigned int*) ((char*) dst + 2);
				}
				src = (unsigned int*) ((char*) src + (unsigned int) (*(unsigned short*) &src[1]) * 2);
			} while (--spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			*(int*) 0xf8a108 = *(int*) 0xf8a110;
		} while (--rows != 0);
	}
	return;
}
