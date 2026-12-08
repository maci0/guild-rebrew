
/* d2_FreeSpriteRemapLut -- if(![0xf8a630] && [0x6f0460]){ m_FreeTracked(h); [0x6f0460]=0; }. */

int m_FreeTracked(int);

extern int shp_SuppressDraw;
void d2_FreeSpriteRemapLut(void)
{
	int h;
	if (shp_SuppressDraw != 0) {
		return;
	}
	h = *(int*) 0x6f0460;
	if (h != 0) {
		m_FreeTracked(h);
		*(int*) 0x6f0460 = 0;
	}
}
