#include <string.h>
extern int d2_RenderSurfaceWidth;

void d2_BlitRleShape8(int x, int y, int dstBase, void* shape)
{
	int stride;
	unsigned int rows;
	int* src;
	char* dst;
	int spans;
	unsigned int cnt;
	int clipTop;

	if (y + ((unsigned short*) shape)[5] <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	stride = d2_RenderSurfaceWidth - ((short*) shape)[3];
	*(unsigned int*) 0xf8a118 = ((unsigned short*) shape)[5];
	*(int*) 0x5feee0 = 0x32;
	clipTop = *(int*) 0x6f045c - y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + ((unsigned short*) shape)[0x15] + clipTop * 4);
		*(unsigned int*) 0xf8a118 -= clipTop;
		y = *(int*) 0x6f045c;
	}
	if (y + ((unsigned short*) shape)[5] - *(int*) 0x5fed60 > 0) {
		*(unsigned int*) 0xf8a118 -= y + ((unsigned short*) shape)[5] - *(int*) 0x5fed60;
	}
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	dst = (char*) (dstBase + x + (unsigned int) d2_RenderSurfaceWidth * y);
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
