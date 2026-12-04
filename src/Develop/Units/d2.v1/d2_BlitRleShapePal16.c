extern int g_67d96c;
void __cdecl d2_BlitRleShapePal16(int x, int y, int dstBase, void* shape)
{
	int pitch;
	unsigned short sh;
	int clipTop;
	int over;
	unsigned int rows;
	unsigned char* src;
	unsigned int* dst;
	int spans;
	unsigned int cnt;
	unsigned short* pal;

	sh = ((unsigned short*) shape)[5];
	if (y + (int) sh <= *(int*) 0x6f045c || y >= *(int*) 0x5fed60) {
		return;
	}
	pitch = g_67d96c;
	*(int*) 0xf8a114 = ((pitch & ~0xffff) | ((unsigned short) ((short) pitch - ((short*) shape)[3]))) << 1;
	*(unsigned int*) 0xf8a118 = (unsigned int) sh;
	*(int*) 0x5feee0 = 0x32;
	clipTop = *(int*) 0x6f045c - y;
	if (clipTop >= 1) {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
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
	dst = (unsigned int*) (dstBase + x * 2 + pitch * 2 * y);
	*(unsigned short*) 0x6f044c = ((unsigned short*) shape)[3];
	*(unsigned short*) 0x6f044e = sh;
	src = (unsigned char*) shape + *(int*) 0x5feee0;
	pal = *(unsigned short**) 0xf8a644;
	if (((char*) shape)[0xd] != 2) {
		while (*(unsigned int*) 0xf8a118 != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src * 2);
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				for (; cnt != 0; cnt--) {
					*(unsigned short*) dst = pal[*src++];
					dst = (unsigned int*) ((char*) dst + 2);
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			(*(unsigned int*) 0xf8a118)--;
		}
	} else {
		while (rows != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				unsigned int origCnt;
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				origCnt = *(unsigned int*) (src + 4);
				cnt = origCnt;
				src += 8;
				if (cnt != 0) {
					if (cnt & 1) {
						*(unsigned short*) dst = (unsigned short) (*(unsigned short*) dst >> 1 & 0x3def);
						dst = (unsigned int*) ((char*) dst + 2);
					}
					for (cnt >>= 1; cnt != 0; cnt--) {
						*dst = *dst >> 1 & 0x3defbdef;
						dst++;
					}
					src += (origCnt & 0xffff) * 2;
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		}
	}
}
