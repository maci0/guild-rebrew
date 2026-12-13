#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>

void d2_BlitRleShape16(int x, int y, int dstBase, void* shape)
{
	int rowStep;
	unsigned int sh;
	int clipTop;
	int curY;
	int over;
	int rows;
	unsigned short* src;
	unsigned int* dst;
	int spans;
	unsigned int cnt;
	unsigned int mode;
	unsigned short* lut;
	unsigned int fillCol;
	unsigned int tmp;

	sh = ((unsigned short*) shape)[5];
	dst = (unsigned int*) dstBase;
	if (y + (int) sh <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	dst = (unsigned int*) ((char*) dst + x * 2);
	rowStep = (d2_RenderSurfaceWidth - ((unsigned short*) shape)[3]) * 2;
	*(int*) 0xf8a114 = rowStep;
	*(unsigned int*) 0xf8a118 = sh;
	*(int*) 0x5feee0 = 0x32;
	curY = y;
	clipTop = *(int*) 0x6f045c - curY;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
		*(unsigned int*) 0xf8a118 = (unsigned int) sh - (unsigned int) clipTop;
		curY = *(int*) 0x6f045c;
	}
	over = y + ((unsigned short*) shape)[5] - *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
		if (*(int*) 0xf8a118 <= 0) {
			return;
		}
	}
	dst = (unsigned int*) ((char*) dst + d2_RenderSurfaceWidth * 2 * (unsigned int) curY);
	rows = *(int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	*(unsigned short*) 0x6f044c = ((unsigned short*) shape)[3];
	*(unsigned short*) 0x6f044e = sh;
	mode = ((unsigned char*) shape)[0xd];
	src = (unsigned short*) ((char*) shape + *(int*) 0x5feee0);
	switch (mode) {
	case 0:
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = *src;
						dst = (unsigned int*) ((char*) dst + 2);
						src++;
					}
					cnt >>= 1;
					memcpy(dst, src, cnt * 4);
					dst += cnt;
					src += cnt * 2;
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + rowStep);
			rows--;
		} while (rows != 0);
		break;
	case 1:
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						tmp = (*(unsigned short*) dst >> 1 & 0x3def) + *src;
						*(unsigned short*) dst = tmp;
						src++;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					cnt >>= 1;
					if (cnt != 0) {
						do {
							tmp = (*dst >> 1 & 0x3defbdef) + *(unsigned int*) src;
							*dst = tmp;
							dst++;
							src += 2;
							cnt--;
						} while (cnt != 0);
					}
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		break;
	case 2:
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						tmp = *(unsigned short*) dst >> 1 & shp_HalfPixelMask16;
						*(unsigned short*) dst = tmp;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					cnt >>= 1;
					if (cnt != 0) {
						do {
							tmp = *dst >> 1 & *(unsigned int*) 0xf8a640;
							*dst = tmp;
							dst++;
							cnt--;
						} while (cnt != 0);
					}
				}
				src += src[-2];
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		break;
	case 3:
		lut = *(unsigned short**) 0x6f0460;
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					do {
						tmp = lut[*(unsigned short*) dst];
						*(unsigned short*) dst = tmp;
						dst = (unsigned int*) ((char*) dst + 2);
						cnt--;
					} while (cnt != 0);
					src += src[-2];
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		break;
	case 4:
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						tmp = (*(unsigned short*) dst >> 1 & 0x3def) + *src;
						*(unsigned short*) dst = tmp;
						src++;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					cnt >>= 1;
					if (cnt != 0) {
						do {
							tmp = (*dst >> 1 & 0x3defbdef) + *(unsigned int*) src;
							*dst = tmp;
							dst++;
							src += 2;
							cnt--;
						} while (cnt != 0);
					}
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		break;
	case 5:
		fillCol = *(unsigned int*) 0xf8a638;
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = fillCol;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					cnt >>= 1;
					if (cnt != 0) {
						do {
							*dst = fillCol;
							dst++;
							cnt--;
						} while (cnt != 0);
					}
				}
				src += src[-2];
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		break;
	default:
		break;
	}
}
