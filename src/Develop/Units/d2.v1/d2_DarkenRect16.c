extern int d2_RenderSurfaceWidth;
void d2_DarkenRect16(unsigned int* dst, unsigned int width, int height)
{
	unsigned int* esi;
	unsigned int* edi;
	unsigned int cnt;
	unsigned int pitch;
	unsigned int diff;
	unsigned short tmp16;
	unsigned int tmp32;

	esi = dst;
	edi = dst;
	*(unsigned int*) 0xf8a634 = width;
	do {
		cnt = *(unsigned int*) 0xf8a634;
		if ((cnt & 1) == 1) {
			tmp16 = *(unsigned short*) esi;
			tmp16 >>= 1;
			tmp16 &= 0x3def;
			*(unsigned short*) edi = tmp16;
			edi = (unsigned int*) ((char*) edi + 2);
			esi = (unsigned int*) ((char*) esi + 2);
		}
		cnt >>= 1;
		do {
			tmp32 = *edi;
			tmp32 >>= 1;
			tmp32 &= 0x3defbdef;
			*edi = tmp32;
			edi++;
			cnt--;
		} while (cnt != 0);
		pitch = *(unsigned int*) &d2_RenderSurfaceWidth;
		diff = (pitch << 1) - (*(unsigned int*) 0xf8a634 << 1);
		edi = (unsigned int*) ((char*) edi + diff);
		height--;
	} while (height != 0);
}
