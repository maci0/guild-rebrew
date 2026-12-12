#include <string.h>
extern int d2_RenderSurfaceWidth;

void d2_BlitRleShape8(int x, int y, int dstBase, void* shape)
{
	int pitch;
	int sw;
	int sh;
	int clipTop;
	int over;
	unsigned int rows;
	int* src;
	char* dst;
	int spans;
	unsigned int cnt;

	sh = ((unsigned short*) shape)[5];
	if (y + sh <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	pitch = d2_RenderSurfaceWidth - ((unsigned short*) shape)[3];
	*(unsigned int*) 0xf8a118 = sh;
	*(int*) 0x5feee0 = 0x32;
	dstBase += x;
	clipTop = *(int*) 0x6f045c - y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + ((unsigned short*) shape)[0x15] + clipTop * 4);
		*(unsigned int*) 0xf8a118 -= clipTop;
		y = *(int*) 0x6f045c;
	}
	over = (y + sh) - *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
	}
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	dst = (char*) (dstBase + d2_RenderSurfaceWidth * y);
	*(unsigned short*) 0x6f044c = ((unsigned short*) shape)[3];
	*(unsigned short*) 0x6f044e = ((unsigned short*) shape)[5];
	src = (int*) ((char*) shape + *(int*) 0x5feee0);
	do {
		spans = *src++;
		do {
			dst += src[0];
			cnt = src[1];
			src += 2;
			if (cnt != 0) {
				unsigned short* wd;
				unsigned short* ws;
				if (cnt & 1) {
					*dst++ = *(char*) src;
					src = (int*) ((char*) src + 1);
				}
				cnt >>= 1;
				wd = (unsigned short*) dst;
				ws = (unsigned short*) src;
				while (cnt != 0) {
					*wd++ = *ws++;
					cnt--;
				}
				dst = (char*) wd;
				src = (int*) ws;
			}
			spans--;
		} while (spans != 0);
		dst += pitch;
		rows--;
	} while (rows != 0);
}
