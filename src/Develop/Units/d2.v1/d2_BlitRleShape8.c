#include <string.h>
extern int d2_RenderSurfaceWidth;
extern int d2_ClipTop;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;

void d2_BlitRleShape8(int x, int y, int dstBase, void* shape)
{
	int pitch;
	int clipTop;
	int over;
	unsigned int rows;
	char* src;
	char* dst;
	unsigned short* sdst;
	unsigned short* ssrc;
	int spans;
	unsigned int cnt;
	unsigned int words;
	int adj;
	int curY;
	int bottom;

	src = (char*) shape;
	curY = y;
	bottom = curY + ((unsigned short*) src)[5];
	if (bottom <= d2_ClipTop || curY >= *(int*) 0x5fed60) {
		return;
	}
	pitch = d2_RenderSurfaceWidth;
	adj = pitch - ((unsigned short*) src)[3];
	*(unsigned int*) 0xf8a118 = ((unsigned short*) src)[5];
	clipTop = d2_ClipTop - curY;
	dst = (char*) dstBase + x;
	*(int*) 0x5feee0 = 0x32;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) (src + ((unsigned short*) src)[0x15] + clipTop * 4);
		*(unsigned int*) 0xf8a118 -= (unsigned int) clipTop;
		curY = d2_ClipTop;
	}
	bottom = curY + ((unsigned short*) src)[5];
	over = bottom - *(int*) 0x5fed60;
	if (over > 0) {
		*(unsigned int*) 0xf8a118 -= (unsigned int) over;
	}
	dst += (unsigned int) d2_RenderSurfaceWidth * (unsigned int) curY;
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	d2_LastDrawnShapeWidth = ((unsigned short*) src)[3];
	d2_LastDrawnShapeHeight = ((unsigned short*) src)[5];
	src += *(int*) 0x5feee0;
	do {
		spans = *(int*) src;
		src += 4;
		do {
			dst += *(int*) src;
			cnt = *(unsigned int*) (src + 4);
			src += 8;
			if (cnt != 0) {
				if ((cnt & 1U) != 0) {
					*dst++ = *src;
					src++;
				}
				words = cnt >> 1;
				sdst = (unsigned short*) dst;
				ssrc = (unsigned short*) src;
				if (words != 0) {
					do {
						*sdst++ = *ssrc++;
					} while (--words != 0);
				}
				dst = (char*) sdst;
				src = (char*) ssrc;
			}
		} while (--spans != 0);
		dst += adj;
	} while (--rows != 0);
}
