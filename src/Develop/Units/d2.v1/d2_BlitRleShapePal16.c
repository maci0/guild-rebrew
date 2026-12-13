extern int d2_RenderSurfaceWidth;
void d2_BlitRleShapePal16(int x, int y, int dstBase, void* shape)
{
	int pitch;
	int sh;
	unsigned int shUi;
	unsigned short shv;
	unsigned short wv;
	int clipTop;
	int over;
	unsigned int rows;
	unsigned char* src;
	unsigned int* dst;
	unsigned short* dsts;
	unsigned int* dsti;
	int spans;
	unsigned int cnt;
	unsigned int idx;
	unsigned int upitch;
	unsigned short* pal;
	unsigned short tmp;
	unsigned char mode;

	shv = ((unsigned short*) shape)[5];
	shUi = shv;
	dst = (unsigned int*) dstBase;
	dst = (unsigned int*) ((char*) dst + (x << 1));
	over = y;
	over += shUi;
	if (over <= *(int*) 0x6f045c) {
		return;
	}
	if (y >= *(int*) 0x5fed60) {
		return;
	}
	wv = (unsigned short) d2_RenderSurfaceWidth;
	wv -= ((unsigned short*) shape)[3];
	*(int*) 0xf8a114 = wv << 1;
	*(unsigned int*) 0xf8a118 = shUi;
	*(int*) 0x5feee0 = 0x32;
	clipTop = *(int*) 0x6f045c;
	clipTop -= y;
	if (clipTop <= 0) {
	}
	else {
		*(int*) 0x5feee0 = *(int*) ((char*) shape + clipTop * 4 + *(int*) ((char*) shape + 0x2a));
		*(unsigned int*) 0xf8a118 -= clipTop;
		y = *(int*) 0x6f045c;
	}
	over = y;
	over += ((unsigned short*) shape)[5];
	over -= *(int*) 0x5fed60;
	if (over <= 0) {
	}
	else {
		*(unsigned int*) 0xf8a118 -= over;
	}
	upitch = d2_RenderSurfaceWidth << 1;
	dst = (unsigned int*) ((char*) dst + upitch * (unsigned int) y);
	rows = *(unsigned int*) 0xf8a118;
	if (rows == 0) {
		return;
	}
	*(unsigned short*) 0x6f044c = ((unsigned short*) shape)[3];
	*(unsigned short*) 0x6f044e = ((unsigned short*) shape)[5];
	src = (unsigned char*) shape + *(int*) 0x5feee0;
	mode = ((unsigned char*) shape)[0xd];
	switch (mode) {
	default:
	case 0:

		idx = 0;
		while (*(unsigned int*) 0xf8a118 != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				pitch = *(int*) src;
				pitch <<= 1;
				dst = (unsigned int*) ((char*) dst + pitch);
				dsts = (unsigned short*) dst;
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				if (cnt != 0) {
					do {
						idx = *src;
						*dsts = (*(unsigned short**) 0xf8a644)[idx];
						dsts++;
						src++;
					} while (--cnt != 0);
				}
				dst = (unsigned int*) dsts;
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			(*(unsigned int*) 0xf8a118)--;
		}
		break;
	case 1:
		pal = *(unsigned short**) 0x6f0460;
		while (rows != 0) {
			spans = *(int*) src;
			src += 4;
			do {
				dst = (unsigned int*) ((char*) dst + *(int*) src);
				dsts = (unsigned short*) dst;
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				if (cnt != 0) {
					do {
						tmp = *dsts;
						tmp = pal[tmp];
						*dsts = tmp;
						dsts++;
					} while (--cnt != 0);
					cnt = ((unsigned short*) (src - 4))[0];
					cnt <<= 1;
					src += cnt;
					dst = (unsigned int*) dsts;
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) dsts;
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
				dsti = dst;
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				if (cnt != 0) {
					if (cnt & 1) {
						tmp = *(unsigned short*) dsti;
						tmp = (tmp >> 1 & 0x3def) + *(unsigned short*) src;
						*(unsigned short*) dsti = tmp;
						src += 2;
						dsti = (unsigned int*) ((char*) dsti + 2);
					}
					cnt >>= 1;
					do {
						upitch = *dsti;
						upitch = upitch >> 1 & 0x3defbdef;
						upitch += *(unsigned int*) src;
						*dsti = upitch;
						dsti++;
						src += 4;
					} while (--cnt != 0);
					dst = dsti;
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
				dsti = dst;
				cnt = *(unsigned int*) (src + 4);
				src += 8;
				if (cnt != 0) {
					if (cnt & 1) {
						tmp = *(unsigned short*) dsti;
						tmp = tmp >> 1 & 0x3def;
						*(unsigned short*) dsti = tmp;
						dsti = (unsigned int*) ((char*) dsti + 2);
					}
					cnt >>= 1;
					do {
						upitch = *dsti;
						upitch = upitch >> 1 & 0x3defbdef;
						*dsti = upitch;
						dsti++;
					} while (--cnt != 0);
					cnt = ((unsigned short*) (src - 4))[0];
					cnt <<= 1;
					src += cnt;
					dst = dsti;
				}
				spans--;
			} while (spans != 0);
			dst = (unsigned int*) ((char*) dst + *(int*) 0xf8a114);
			rows--;
		}
		break;
	}
}
