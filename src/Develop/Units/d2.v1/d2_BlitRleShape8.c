#include <string.h>
extern int d2_RenderSurfaceWidth;

void d2_BlitRleShape8(int x, int y, int dstBase, void* shape)
{
	int pitchMinusSw;
	int clipTop;
	int over;
	unsigned int rows;
	int spans;
	unsigned int cnt;
	int dst;
	int* src;

	if (y + (int) ((unsigned short*) shape)[5] <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	pitchMinusSw = *(int*) 0x5fed64 - (int) ((short*) shape)[3];
	*(unsigned int*) 0xf8a118 = (unsigned int) ((unsigned short*) shape)[5];
	*(int*) 0x5feee0 = 0x32;
	dst = dstBase + x;
	clipTop = *(int*) 0x6f045c - y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + ((unsigned short*) shape)[0x15] + clipTop * 4);
		*(unsigned int*) 0xf8a118 -= (unsigned int) clipTop;
		y = *(int*) 0x6f045c;
	}
	over = y + (int) ((short*) shape)[5] - *(int*) 0x5fed60;
	if (over > 0) {
		*(unsigned int*) 0xf8a118 -= (unsigned int) over;
	}
	dst += *(int*) 0x5fed64 * y;
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	*(unsigned short*) 0x6f044c = (unsigned short) ((short*) shape)[3];
	*(unsigned short*) 0x6f044e = ((unsigned short*) shape)[5];
	src = (int*) ((char*) shape + *(int*) 0x5feee0);
	do {
		spans = *src;
		src++;
		do {
			dst += src[0];
			cnt = src[1];
			src += 2;
			if (cnt != 0) {
				if (cnt & 1) {
					*(char*) dst = *(char*) src;
					dst++;
					src = (int*) ((char*) src + 1);
				}
				cnt >>= 1;
				while (cnt != 0) {
					*(unsigned short*) dst = *(unsigned short*) src;
					dst += 2;
					src = (int*) ((char*) src + 2);
					cnt--;
				}
			}
			spans--;
		} while (spans != 0);
		dst += pitchMinusSw;
		rows--;
	} while (rows != 0);
}
