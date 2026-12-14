void m_FreeTracked(int);

/* ADDRESS: GOLDTL 0x00408240 */
/* ADDRESS: GOLDDE 0x004073e0 */
void ch_FreeMap(int allocation)
{
	m_FreeTracked(allocation);
}
