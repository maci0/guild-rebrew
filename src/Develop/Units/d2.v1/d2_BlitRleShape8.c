#include <string.h>
extern int d2_RenderSurfaceWidth;

void d2_BlitRleShape8(int x, int y, int dstBase, void* shape)
{
	int pitch;
	short sw;
	unsigned short sh;
	int clipTop;
	int over;
	unsigned int rows;
	int* src;
	char* dst;
	int spans;
	unsigned int cnt;
	unsigned int words;
	int adj;

	sh = ((unsigned short*) shape)[5];
	if (y + (int) sh <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	sw = ((short*) shape)[3];
	pitch = d2_RenderSurfaceWidth;
	adj = pitch - (int) sw;
	*(unsigned int*) 0xf8a118 = (unsigned int) sh;
	*(int*) 0x5feee0 = 0x32;
	clipTop = *(int*) 0x6f045c - y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + ((unsigned short*) shape)[0x15] + clipTop * 4);
		*(unsigned int*) 0xf8a118 -= (unsigned int) clipTop;
		y = *(int*) 0x6f045c;
	}
	over = y + (int) sh - *(int*) 0x5fed60;
	if (over > 0) {
		*(unsigned int*) 0xf8a118 -= (unsigned int) over;
	}
	dst = (char*) dstBase + x;
	dst += d2_RenderSurfaceWidth * (unsigned int) y;
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	*(unsigned short*) 0x6f044c = (unsigned short) sw;
	*(unsigned short*) 0x6f044e = sh;
	src = (int*) ((char*) shape + *(int*) 0x5feee0);
	do {
		spans = *src++;
		do {
			dst += src[0];
			cnt = src[1];
			src += 2;
			if (cnt != 0) {
				if (cnt & 1U) {
					*dst++ = *(char*) src;
					src = (int*) ((char*) src + 1);
				}
				words = cnt >> 1;
				while (words != 0) {
					*(unsigned short*) dst = *(unsigned short*) src;
					dst += 2;
					src = (int*) ((char*) src + 2);
					words--;
				}
			}
		} while (--spans != 0);
		dst += adj;
	} while (--rows != 0);
}
