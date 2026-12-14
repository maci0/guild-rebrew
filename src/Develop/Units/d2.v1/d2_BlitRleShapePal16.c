extern int d2_RenderSurfaceWidth;
extern int d2_ClipTop;
extern short d2_LastDrawnShapeWidth;
extern short d2_LastDrawnShapeHeight;
void d2_BlitRleShapePal16(int x, int y, int dstBase, void* shape)
{
	int pitch;
	unsigned int sh;
	int clipTop;
	int over;
	unsigned int rows;
	unsigned char* src;
	unsigned int* dst;
	int spans;
	unsigned int cnt;
	unsigned short* pal;

	sh = ((unsigned short*) shape)[5];
	if (y + (int) sh <= d2_ClipTop || y >= *(int*) 0x5fed60) {
		return;
	}
	pitch = d2_RenderSurfaceWidth;
	*(int*) 0xf8a114 = (pitch - ((short*) shape)[3]) << 1;
	*(unsigned int*) 0xf8a118 = sh;
	*(int*) 0x5feee0 = 0x32;
	dst = (unsigned int*) (dstBase + (x << 1));
	clipTop = d2_ClipTop - y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
		*(unsigned int*) 0xf8a118 -= clipTop;
		y = d2_ClipTop;
	}
	over = y + sh - *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
	}
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	dst = (unsigned int*) ((char*) dst + d2_RenderSurfaceWidth * 2 * y);
	d2_LastDrawnShapeWidth = ((unsigned short*) shape)[3];
	d2_LastDrawnShapeHeight = sh;
	src = (unsigned char*) shape + *(int*) 0x5feee0;
	switch (((char*) shape)[0xd]) {
	case 1:
		pal = *(unsigned short**) 0x6f0460;
		while (rows != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				if (cnt != 0) {
					for (; cnt != 0; cnt--) {
						*(unsigned short*) dst = pal[*(unsigned short*) dst];
						dst = (unsigned int*) ((char*) dst + 2);
					}
					src += (*(unsigned short*) (src - 4) << 1);
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		}
		break;
	case 2:
		while (rows != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def);
						dst = (unsigned int*) ((char*) dst + 2);
					}
					cnt >>= 1;
					do {
						*dst = *dst >> 1 & 0x3defbdef;
						dst++;
					} while (--cnt != 0);
					src += (*(unsigned short*) (src - 4) << 1);
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		}
		break;
	case 3:
		while (rows != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def) + *(unsigned short*) src;
						src += 2;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					cnt >>= 1;
					do {
						*dst = (*dst >> 1 & 0x3defbdef) + *(unsigned int*) src;
						dst++;
						src += 4;
					} while (--cnt != 0);
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		}
		break;
	default:
		while (*(unsigned int*) 0xf8a118 != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				dst = (unsigned int*) ((char*) dst + (*(int*) src << 1));
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				for (; cnt != 0; cnt--) {
					*(unsigned short*) dst = (*(unsigned short**) 0xf8a644)[*src++];
					dst = (unsigned int*) ((char*) dst + 2);
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			(*(unsigned int*) 0xf8a118)--;
		}
		break;
	}
}
