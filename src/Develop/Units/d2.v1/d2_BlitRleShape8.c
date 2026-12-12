#include <string.h>
extern int d2_RenderSurfaceWidth;

void d2_BlitRleShape8(int x, int y, int dstBase, void* shape)
{
	unsigned short pitchMinus;
	int clipTop;
	int over;
	unsigned int rows;
	char* src;
	char* dst;
	int spans;
	unsigned int cnt;

	if (y + ((unsigned short*) shape)[5] <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	pitchMinus = d2_RenderSurfaceWidth - ((unsigned short*) shape)[3];
	*(unsigned int*) 0xf8a118 = ((unsigned short*) shape)[5];
	*(int*) 0x5feee0 = 0x32;
	dst = (char*) (dstBase + x);
	src = (char*) shape;
	clipTop = *(int*) 0x6f045c - y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) (src + ((unsigned short*) src)[0x15] + clipTop * 4);
		*(unsigned int*) 0xf8a118 -= clipTop;
		y = *(int*) 0x6f045c;
	}
	over = y + ((unsigned short*) shape)[5] - *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
	}
	dst += (unsigned int) d2_RenderSurfaceWidth * (unsigned int) y;
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	*(unsigned short*) 0x6f044c = ((unsigned short*) shape)[3];
	*(unsigned short*) 0x6f044e = ((unsigned short*) shape)[5];
	src += *(int*) 0x5feee0;
	do {
		spans = *(int*) src;
		src += 4;
		do {
			dst += *(int*) src;
			cnt = *(unsigned int*) (src + 4);
			src += 8;
			if (cnt != 0) {
				if ((cnt & 1) != 0) {
					*dst++ = *src++;
				}
				cnt >>= 1;
				for (; cnt != 0; cnt--) {
					*(unsigned short*) dst = *(unsigned short*) src;
					dst += 2;
					src += 2;
				}
			}
			spans--;
		} while (spans != 0);
		dst += pitchMinus;
		rows--;
	} while (rows != 0);
}
