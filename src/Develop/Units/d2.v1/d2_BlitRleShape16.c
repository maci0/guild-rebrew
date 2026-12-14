#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern int d2_ClipTop;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;

void d2_BlitRleShape16(int x, int y, int dstBase, void* shape)
{
	unsigned int* dst;
	unsigned short* src;
	int rows;
	int rowStep;
	int spans;
	unsigned int cnt;
	char mode;
	unsigned short sh;
	int clipTop;
	int curY;
	int over;
	int tmp;
	int off;
	unsigned int uoff;
	unsigned short tmpS;
	tmp = ((unsigned short*) shape)[5];
	sh = (unsigned short) tmp;
	if (y + tmp <= d2_ClipTop || y >= *(int*) 0x5fed60) {
		return;
	}
	dst = (unsigned int*) dstBase;
	rowStep = d2_RenderSurfaceWidth - ((short*) shape)[3];
	rowStep <<= 1;
	*(int*) 0xf8a114 = rowStep;
	*(unsigned int*) 0xf8a118 = tmp;
	*(int*) 0x5feee0 = 0x32;
	tmp = x;
	tmp <<= 1;
	dst = (unsigned int*) ((char*) dst + tmp);
	clipTop = d2_ClipTop;
	clipTop -= y;
	curY = y;
	if (clipTop > 0) {
		off = *(int*) ((char*) shape + 0x2a);
		tmp = clipTop;
		tmp <<= 2;
		off += tmp;
		*(int*) 0x5feee0 = *(int*) ((char*) shape + off);
		*(unsigned int*) 0xf8a118 -= clipTop;
		curY = d2_ClipTop;
	}
	over = y;
	over += ((unsigned short*) shape)[5];
	over -= *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
		if (*(int*) 0xf8a118 <= 0) {
			return;
		}
	}
	uoff = d2_RenderSurfaceWidth;
	uoff <<= 1;
	uoff *= (unsigned int) curY;
	dst = (unsigned int*) ((char*) dst + uoff);
	rows = *(int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	d2_LastDrawnShapeWidth = ((unsigned short*) shape)[3];
	d2_LastDrawnShapeHeight = sh;
	mode = ((char*) shape)[0xd];
	src = (unsigned short*) ((char*) shape + *(int*) 0x5feee0);
	if (mode == 1) {
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						tmpS = *(unsigned short*) dst;
						tmpS >>= 1;
						tmpS &= 0x3def;
						tmpS += *src;
						*(unsigned short*) dst = tmpS;
						src++;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = (*dst >> 1) & 0x3defbdef;
						*dst += *(unsigned int*) src;
						dst++;
						src += 2;
					}
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		return;
	}
	else if (mode == 4) {
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						tmpS = *(unsigned short*) dst;
						tmpS >>= 1;
						tmpS &= 0x3def;
						tmpS += *src;
						*(unsigned short*) dst = tmpS;
						src++;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = (*dst >> 1) & 0x3defbdef;
						*dst += *(unsigned int*) src;
						dst++;
						src += 2;
					}
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		return;
	}
	else if (mode == 2) {
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						tmpS = *(unsigned short*) dst;
						tmpS >>= 1;
						tmpS &= shp_HalfPixelMask16;
						*(unsigned short*) dst = tmpS;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = (*dst >> 1) & *(unsigned int*) 0xf8a640;
						dst++;
					}
				}
				cnt = src[-2];
				cnt <<= 1;
				src = (unsigned short*) ((char*) src + cnt);
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		return;
	}
	else if (mode == 3) {
		unsigned short* lut;
		lut = *(unsigned short**) 0x6f0460;
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					do {
						tmpS = *(unsigned short*) dst;
						tmpS = lut[tmpS];
						*(unsigned short*) dst = tmpS;
						dst = (unsigned int*) ((char*) dst + 2);
					} while (--cnt != 0);
					cnt = src[-2];
					cnt <<= 1;
					src = (unsigned short*) ((char*) src + cnt);
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		return;
	}
	else if (mode == 5) {
		unsigned int fillCol;
		fillCol = *(unsigned int*) 0xf8a638;
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = fillCol;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = fillCol;
						dst++;
					}
				}
				cnt = src[-2];
				cnt <<= 1;
				src = (unsigned short*) ((char*) src + cnt);
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		} while (rows != 0);
		return;
	}
	else {
		do {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = *src;
						dst = (unsigned int*) ((char*) dst + 2);
						src++;
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst++ = *(unsigned int*) src;
						src += 2;
					}
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + rowStep);
			rows--;
		} while (rows != 0);
	}
}
