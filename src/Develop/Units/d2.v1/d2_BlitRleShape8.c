#include <string.h>
extern int d2_RenderSurfaceWidth;

void d2_BlitRleShape8(int x, int y, int dstBase, void* shape)
{
	int pitch;
	unsigned short sw;
	unsigned short sh;
	int clipTop;
	int over;
	unsigned int rows;
	int* src;
	char* dst;
	int spans;
	unsigned int cnt;
	unsigned short* wsrc;
	unsigned short* wdst;
	unsigned int wcnt;

	if (y + ((unsigned short*) shape)[5] <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	pitch = d2_RenderSurfaceWidth - ((short*) shape)[3];
	sh = ((unsigned short*) shape)[5];
	*(unsigned int*) 0xf8a118 = sh;
	*(int*) 0x5feee0 = 0x32;
	dst = (char*) dstBase;
	dst += x;
	clipTop = *(int*) 0x6f045c - y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + ((unsigned short*) shape)[0x15] + clipTop * 4);
		*(unsigned int*) 0xf8a118 -= clipTop;
		y = *(int*) 0x6f045c;
	}
	over = (y + ((unsigned short*) shape)[5]) - *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
	}
	dst += d2_RenderSurfaceWidth * (unsigned int) y;
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	sw = ((short*) shape)[3];
	*(unsigned short*) 0x6f044c = sw;
	sh = ((unsigned short*) shape)[5];
	*(unsigned short*) 0x6f044e = sh;
	src = (int*) ((char*) shape + *(int*) 0x5feee0);
	do {
		spans = *src++;
		do {
			dst += src[0];
			cnt = src[1];
			src += 2;
			if (cnt != 0) {
				if (cnt & 1) {
					*dst++ = *(char*) src;
					src = (int*) ((char*) src + 1);
				}
				wsrc = (unsigned short*) src;
				wdst = (unsigned short*) dst;
				wcnt = cnt >> 1;
				while (wcnt != 0) {
					*wdst++ = *wsrc++;
					wcnt--;
				}
				dst = (char*) wdst;
				src = (int*) wsrc;
			}
			spans--;
		} while (spans != 0);
		dst += pitch;
		rows--;
	} while (rows != 0);
}
