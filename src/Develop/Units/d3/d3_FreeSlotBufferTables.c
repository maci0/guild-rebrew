/* The surface descriptions of d3_InitSnowMipMaps, seen as 31 words each. */
extern unsigned int d3_SnowMips16[9][31];
extern unsigned int d3_SnowMips32[9][31];
extern unsigned int d3_SnowMips8[9][31];
extern unsigned int d3_SnowDither[9][31];
void m_FreeTracked(int);

/* ADDRESS: GOLD 0x004175c0 */
/* ADDRESS: GOLDDE 0x004175c0 */
void d3_FreeSlotBufferTables(void)
{
	int p;

	for (p = ((int) d3_SnowMips8 + 0x24); p < ((int) &d3_SnowMips8 + 0x480); p += 0x7c) {
		m_FreeTracked(*(int*) p);
		*(int*) p = 0;
	}
	for (p = ((int) d3_SnowMips16 + 0x24); p < ((int) &d3_SnowMips16 + 0x480); p += 0x7c) {
		m_FreeTracked(*(int*) p);
		*(int*) p = 0;
	}
	for (p = ((int) d3_SnowMips32 + 0x24); p < ((int) &d3_SnowMips32 + 0x480); p += 0x7c) {
		m_FreeTracked(*(int*) p);
		*(int*) p = 0;
	}
	for (p = ((int) d3_SnowDither + 0x24); p < ((int) &d3_SnowDither + 0x480); p += 0x7c) {
		m_FreeTracked(*(int*) p);
		*(int*) p = 0;
	}
}
