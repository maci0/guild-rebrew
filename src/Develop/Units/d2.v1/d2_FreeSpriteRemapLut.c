/* d2_FreeSpriteRemapLut -- if(![0xf8a630] && [0x6f0460]){ m_FreeTracked(h); [0x6f0460]=0; }. */

int m_FreeTracked(int);

extern int shp_SuppressDraw;
extern unsigned short* shp_ColorRemapTable16;
/* ADDRESS: GOLDDE 0x00479ee0 */
void d2_FreeSpriteRemapLut(void)
{
	int h;
	if (shp_SuppressDraw != 0) {
		return;
	}
	h = (int) shp_ColorRemapTable16;
	if (h != 0) {
		m_FreeTracked(h);
		shp_ColorRemapTable16 = 0;
	}
}
