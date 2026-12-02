
// fcn_00479ed0 — if(![0xf8a630] && [0x6f0460]){ m_FreeTracked(h); [0x6f0460]=0; }.

int __cdecl m_FreeTracked(int);

void __cdecl d2_FreeSpriteRemapLut(void)
{
	int h;
	if (*(int*) 0xf8a630 != 0) {
		return;
	}
	h = *(int*) 0x6f0460;
	if (h != 0) {
		m_FreeTracked(h);
		*(int*) 0x6f0460 = 0;
	}
}
