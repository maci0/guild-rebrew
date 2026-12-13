extern int d2_RenderSurfaceWidth;
void d2_BlitRleShapePal16(int x, int y, int dstBase, void* shape)
{
	unsigned short sh;
	unsigned int shx;
	int clipTop;
	int over;
	unsigned int rows;
	unsigned char* src;
	unsigned int* dst;
	int spans;
	unsigned int cnt;
	unsigned int origCnt;
	unsigned short* pal;
	unsigned short* pal1;
	int limit;

	shx = 0;
	shx = ((unsigned short*) shape)[5];
	sh = ((unsigned short*) shape)[5];
	if (y + (int) shx <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	limit = d2_RenderSurfaceWidth;
	limit = (limit & ~0xffff) | ((unsigned short) ((short) limit - ((short*) shape)[3]));
	*(int*) 0xf8a114 = limit << 1;
	shx = 0;
	shx = ((unsigned short*) shape)[5];
	*(unsigned int*) 0xf8a118 = shx;
	*(int*) 0x5feee0 = 0x32;
	clipTop = *(int*) 0x6f045c - y;
	if (clipTop > 0) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
		*(unsigned int*) 0xf8a118 -= clipTop;
		y = *(int*) 0x6f045c;
	}
	over = y + (int) sh - *(int*) 0x5fed60;
	if (over > 0) {
		*(int*) 0xf8a118 -= over;
	}
	dst = (unsigned int*) dstBase;
	dst = (unsigned int*) ((char*) dst + x * 2);
	dst = (unsigned int*) ((char*) dst + (d2_RenderSurfaceWidth * 2) * y);
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	*(unsigned short*) 0x6f044c = ((unsigned short*) shape)[3];
	*(unsigned short*) 0x6f044e = sh;
	src = (unsigned char*) shape + *(int*) 0x5feee0;
	switch (*((unsigned char*) shape + 0xd)) {
	case 1:
		pal1 = *(unsigned short**) 0x6f0460;
		while (rows != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				if (cnt != 0) {
					for (; cnt != 0; cnt--) {
						*(unsigned short*) dst = pal1[*(unsigned short*) dst];
						dst = (unsigned int*) ((char*) dst + 2);
					}
					src += *(unsigned short*) (src - 4) * 2;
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
					if ((cnt & 1) != 0) {
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def);
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = *dst >> 1 & 0x3defbdef;
						dst++;
					}
					src += *(unsigned short*) (src - 4) * 2;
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
					if ((cnt & 1) != 0) {
						*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def) + *(unsigned short*) src;
						src += 2;
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = (*dst >> 1 & 0x3defbdef) + *(unsigned int*) src;
						src += 4;
						dst++;
					}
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
				dst = (unsigned int*) ((char*) dst + *(int*) src * 2);
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				if (cnt != 0) {
					for (; cnt != 0; cnt--) {
						pal = *(unsigned short**) 0xf8a644;
						*(unsigned short*) dst = pal[*src++];
						dst = (unsigned int*) ((char*) dst + 2);
					}
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			(*(unsigned int*) 0xf8a118)--;
		}
		break;
	}
}
