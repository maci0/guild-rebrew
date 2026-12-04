extern int d2_RenderSurfaceWidth;
void __cdecl d2_DarkenRect16(unsigned int* dst, unsigned int width, int height)
{
	unsigned int cnt;
	unsigned int pitch;

	*(unsigned int*) 0xf8a634 = width;
	do {
		cnt = *(unsigned int*) 0xf8a634;
		if (cnt & 1) {
			*(unsigned short*) dst = (*(unsigned short*) dst >> 1 & 0x3def);
			dst = (unsigned int*) ((char*) dst + 2);
		}
		cnt >>= 1;
		while (cnt != 0) {
			*dst = *dst >> 1 & 0x3defbdef;
			dst++;
			cnt--;
		}
		pitch = *(unsigned int*) &d2_RenderSurfaceWidth;
		dst = (unsigned int*) ((char*) dst + (pitch - *(unsigned int*) 0xf8a634) * 2);
		height--;
	} while (height != 0);
}
