int __cdecl d2_CreateOverlaySprite(int, int, int, int, int, int, int);
void __cdecl main_RunFrameLoop(int, int);

/* ADDRESS: GOLD 0x004e3060 */
void __cdecl fcn_004e3060(void)
{
	int r;

	if (*(int *)0x6f0d8c != 0)
		return;
	r = d2_CreateOverlaySprite(0, 0, *(short *)0xfb9072, *(short *)0xfb9070, 0x5fea18, 0x5a, 1);
	*(int *)0x6f0da0 = r;
	if ((*(unsigned char *)r & 4) == 0) {
		do {
			main_RunFrameLoop(0, *(int *)0x60d340 | 0x80);
		} while ((*(unsigned char *)*(int *)0x6f0da0 & 4) == 0);
	}
}
