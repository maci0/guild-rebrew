#include <string.h>
extern int g_67d96c;

void __cdecl d2_BlitRleShape8(int x, int y, int dstBase, void* shape)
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

	sh = ((unsigned short*) shape)[5];
	if (y + (int) sh <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	sw = ((short*) shape)[3];
	pitch = g_67d96c;
	*(unsigned int*) 0xf8a118 = (unsigned int) sh;
	*(int*) 0x5feee0 = 0x32;
	clipTop = *(int*) 0x6f045c - y;
	if (clipTop >= 1) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + ((unsigned short*) shape)[0x15] + clipTop * 4);
		*(unsigned int*) 0xf8a118 = (unsigned int) sh - (unsigned int) clipTop;
		y = *(int*) 0x6f045c;
	}
	over = (y + (int) ((short*) shape)[5]) - *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
	}
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	dst = (char*) (dstBase + x + pitch * y);
	*(unsigned short*) 0x6f044c = (unsigned short) sw;
	*(unsigned short*) 0x6f044e = sh;
	src = (int*) ((char*) shape + *(int*) 0x5feee0);
	do {
		spans = *src++;
		do {
			dst += src[0];
			cnt = (unsigned int) src[1];
			src += 2;
			if (cnt != 0) {
				if (cnt & 1) {
					*dst++ = *(char*) src;
					src = (int*) ((char*) src + 1);
				}
				cnt &= ~1U;
				memcpy(dst, src, cnt);
				dst += cnt;
				src = (int*) ((char*) src + cnt);
			}
			spans--;
		} while (spans != 0);
		dst += (pitch - (int) sw);
		rows--;
	} while (rows != 0);
}
