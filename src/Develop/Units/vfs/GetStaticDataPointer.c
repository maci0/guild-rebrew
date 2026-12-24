extern const unsigned long crc_table[256];
/* ADDRESS: GOLDTL 0x0045d5f0 */
int GetStaticDataPointer(void)
{
	return ((int) crc_table);
}
