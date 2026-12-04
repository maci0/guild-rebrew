#include <string.h>
extern int g_67d96c;

void __cdecl d2_BlitRleShape16(int x, int y, int dstBase, void* shape)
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

	fillCol = *(unsigned int*) 0xf8a638;
	lut = *(unsigned short**) 0x6f0460;
	sh = ((unsigned short*) shape)[5];
	if (y + (int) sh <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	pitch = g_67d96c;
	rowStep = ((pitch & ~0xffff) | ((unsigned short) ((short) pitch - ((short*) shape)[3]))) * 2;
	*(int*) 0xf8a114 = rowStep;
	*(unsigned int*) 0xf8a118 = (unsigned int) sh;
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
	mode = ((char*) shape)[0xd];
	src = (unsigned short*) ((char*) shape + *(int*) 0x5feee0);
	if (mode == 1 || mode == 4) {
		while (rows != 0) {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (unsigned short) ((*(unsigned short*) dst >> 1 & 0x3def) + *src);
						src++;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = (*dst >> 1 & 0x3defbdef) + *(unsigned int*) src;
						dst++;
						src += 2;
					}
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		}
		return;
	}
	if (mode == 2) {
		while (rows != 0) {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 2);
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (unsigned short) (*(unsigned short*) dst >> 1 & *(unsigned short*) 0xf8a11c);
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = *dst >> 1 & *(unsigned int*) 0xf8a640;
						dst++;
					}
				}
				src += (unsigned int) src[2] + 4;
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		}
		return;
	}
	if (mode == 3) {
		while (rows != 0) {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 2);
				src += 4;
				if (cnt != 0) {
					unsigned int n = cnt;
					do {
						*(unsigned short*) dst = lut[*(unsigned short*) dst];
						dst = (unsigned int*) ((char*) dst + 2);
						n--;
					} while (n != 0);
					src += cnt;
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		}
		return;
	}
	if (mode == 5) {
		while (rows != 0) {
			spans = *(int*) src;
			src += 2;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 2);
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (unsigned short) fillCol;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = fillCol;
						dst++;
					}
				}
				src += (unsigned int) src[2] + 4;
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		}
		return;
	}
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
}
