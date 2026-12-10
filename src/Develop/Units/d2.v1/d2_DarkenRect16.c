extern int d2_RenderSurfaceWidth;
void d2_DarkenRect16(unsigned int* dst, unsigned int width, int height)
{
	unsigned int* esi;
	unsigned int* edi;
	unsigned int cnt;
	unsigned int pitch;
	unsigned int diff;

	esi = dst;
	edi = dst;
	*(unsigned int*) 0xf8a634 = width;
	do {
		cnt = *(unsigned int*) 0xf8a634;
		if (cnt & 1) {
			*(unsigned short*) edi = (*(unsigned short*) esi >> 1 & 0x3def);
			edi = (unsigned int*) ((char*) edi + 2);
			esi = (unsigned int*) ((char*) esi + 2);
		}
		cnt >>= 1;
		while (cnt != 0) {
			*edi = *edi >> 1 & 0x3defbdef;
			edi++;
			cnt--;
		}
		pitch = *(unsigned int*) &d2_RenderSurfaceWidth;
		diff = (pitch << 1) - (*(unsigned int*) 0xf8a634 << 1);
		edi = (unsigned int*) ((char*) edi + diff);
		height--;
	} while (height != 0);
}
