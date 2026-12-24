extern unsigned int d3t_SnowMipMaps16[9][31];
extern unsigned int d3t_SnowMipMaps32[9][31];
extern unsigned int d3t_SnowMipMaps8[9][31];
extern unsigned int d3t_SnowMipMaps[9][31];
void m_FreeTracked(int);

/* ADDRESS: GOLD 0x004175c0 */
/* ADDRESS: GOLDDE 0x004175c0 */
void d3_FreeSlotBufferTables(void)
{
	int p;

	for (p = ((int) d3t_SnowMipMaps8 + 0x24); p < ((int) &d3t_SnowMipMaps8 + 0x480); p += 0x7c) {
		m_FreeTracked(*(int*) p);
		*(int*) p = 0;
	}
	for (p = ((int) d3t_SnowMipMaps16 + 0x24); p < ((int) &d3t_SnowMipMaps16 + 0x480); p += 0x7c) {
		m_FreeTracked(*(int*) p);
		*(int*) p = 0;
	}
	for (p = ((int) d3t_SnowMipMaps32 + 0x24); p < ((int) &d3t_SnowMipMaps32 + 0x480); p += 0x7c) {
		m_FreeTracked(*(int*) p);
		*(int*) p = 0;
	}
	for (p = ((int) d3t_SnowMipMaps + 0x24); p < ((int) &d3t_SnowMipMaps + 0x480); p += 0x7c) {
		m_FreeTracked(*(int*) p);
		*(int*) p = 0;
	}
}
