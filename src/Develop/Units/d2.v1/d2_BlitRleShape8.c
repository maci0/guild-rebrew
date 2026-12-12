#include <string.h>
extern int d2_RenderSurfaceWidth;

void d2_BlitRleShape8(int x, int y, int dstBase, void* shape)
{
	short adj;
	int clipTop;
	int over;
	unsigned int rows;
	int* src;
	char* dst;
	int spans;
	unsigned int cnt;

	if (y + (int) ((unsigned short*) shape)[5] <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	adj = *(int*) 0x5fed64 - ((short*) shape)[3];
	*(unsigned int*) 0xf8a118 = ((unsigned short*) shape)[5];
	*(int*) 0x5feee0 = 0x32;
	dst = (char*) (dstBase + x);
	clipTop = *(int*) 0x6f045c - y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + ((unsigned short*) shape)[0x15] + clipTop * 4);
		*(unsigned int*) 0xf8a118 -= clipTop;
		y = *(int*) 0x6f045c;
	}
	over = y + (int) ((unsigned short*) shape)[5] - *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
	}
	dst += *(unsigned int*) 0x5fed64 * (unsigned int) y;
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	*(unsigned short*) 0x6f044c = ((short*) shape)[3];
	*(unsigned short*) 0x6f044e = ((unsigned short*) shape)[5];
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
				cnt >>= 1;
				memcpy(dst, src, cnt * 2);
				dst += cnt * 2;
				src = (int*) ((char*) src + cnt * 2);
			}
			spans--;
		} while (spans != 0);
		dst += adj;
		rows--;
	} while (rows != 0);
}
