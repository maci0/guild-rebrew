#include <string.h>
extern int d2_RenderSurfaceWidth;

void d2_BlitRleShape8(int x, int y, int dstBase, void* shape)
{
	int stride;
	int clipTop;
	int over;
	unsigned int rows;
	int* src;
	char* dst;
	int spans;
	unsigned int cnt;

	src = (int*) shape;
	dst = (char*) dstBase;
	if (y + ((unsigned short*) src)[5] <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	stride = d2_RenderSurfaceWidth - ((short*) shape)[3];
	*(unsigned int*) 0xf8a118 = ((unsigned short*) src)[5];
	*(int*) 0x5feee0 = 0x32;
	dst += x;
	clipTop = *(int*) 0x6f045c - y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) src + ((unsigned short*) src)[0x15] + clipTop * 4);
		*(int*) 0xf8a118 -= clipTop;
		y = *(int*) 0x6f045c;
	}
	over = y + ((unsigned short*) src)[5] - *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
	}
	dst += (unsigned int) d2_RenderSurfaceWidth * (unsigned int) y;
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	*(short*) 0x6f044c = ((short*) src)[3];
	*(unsigned short*) 0x6f044e = ((unsigned short*) src)[5];
	src = (int*) ((char*) src + *(int*) 0x5feee0);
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
				cnt &= ~1U;
				memcpy(dst, src, cnt);
				dst += cnt;
				src = (int*) ((char*) src + cnt);
			}
			spans--;
		} while (spans != 0);
		dst += stride;
		rows--;
	} while (rows != 0);
}
