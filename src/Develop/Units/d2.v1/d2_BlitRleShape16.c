#include "Develop/Units/d2.v1/d2_gui.h"
#include <string.h>

void d2_BlitRleShape16(int x, int y, int dstBase, void* shape)
{
	int pitch;
	int rowStep;
	unsigned short sh;
	int clipTop;
	int curY;
	int over;
	int rows;
	unsigned short* src;
	unsigned int* dst;
	int spans;
	unsigned int cnt;
	char mode;
	unsigned short* lut;
	unsigned int fillCol;

	sh = ((unsigned short*) shape)[5];
	if (y + (int) sh <= *(int*) 0x6f045c) {
		return;
	}
	if (y >= *(int*) 0x5fed60) {
		return;
	}
	pitch = d2_RenderSurfaceWidth;
	pitch -= ((short*) shape)[3];
	rowStep = pitch * 2;
	*(int*) 0xf8a114 = rowStep;
	*(unsigned int*) 0xf8a118 = sh;
	*(int*) 0x5feee0 = 0x32;
	clipTop = *(int*) 0x6f045c - y;
	curY = y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
		*(int*) 0xf8a118 -= clipTop;
		curY = *(int*) 0x6f045c;
	}
	over = y + (int) ((short*) shape)[5];
	over -= *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
		if (*(int*) 0xf8a118 <= 0) {
			return;
		}
	}
	dst = (unsigned int*) (dstBase + x * 2);
	dst = (unsigned int*) ((char*) dst + d2_RenderSurfaceWidth * 2 * curY);
	rows = *(int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	*(unsigned short*) 0x6f044c = ((unsigned short*) shape)[3];
	*(unsigned short*) 0x6f044e = sh;
	mode = ((char*) shape)[0xd];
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
						*(unsigned short*) dst = ((*(unsigned short*) dst >> 1 & 0x3def) + *src);
						src++;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					cnt >>= 1;
					if (cnt != 0) {
						do {
							*dst = (*dst >> 1 & 0x3defbdef) + *(unsigned int*) src;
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
						*(unsigned short*) dst = ((*(unsigned short*) dst >> 1 & 0x3def) + *src);
						src++;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					cnt >>= 1;
					if (cnt != 0) {
						do {
							*dst = (*dst >> 1 & 0x3defbdef) + *(unsigned int*) src;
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
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & shp_HalfPixelMask16);
						dst = (unsigned int*) ((char*) dst + 2);
					}
					cnt >>= 1;
					if (cnt != 0) {
						do {
							*dst = *dst >> 1 & *(unsigned int*) 0xf8a640;
							dst++;
							cnt--;
						} while (cnt != 0);
					}
					src += *(unsigned short*) ((char*) src - 4);
				}
				else {
					src += *(unsigned short*) ((char*) src - 4);
				}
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
						*(unsigned short*) dst = lut[*(unsigned short*) dst];
						dst = (unsigned int*) ((char*) dst + 2);
						cnt--;
					} while (cnt != 0);
					src += *(unsigned short*) ((char*) src - 4);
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
						*(unsigned short*) dst = (unsigned short) fillCol;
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
					src += *(unsigned short*) ((char*) src - 4);
				}
				else {
					src += *(unsigned short*) ((char*) src - 4);
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		break;
	default:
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
	}
}
