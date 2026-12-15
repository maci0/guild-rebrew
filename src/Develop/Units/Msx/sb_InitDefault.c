void sb_Init(int, int, int, int, int);

/* ADDRESS: GOLDTL 0x00425860 */
void sb_InitDefault(void)
{
	sb_Init(0, 3, 2, 0x10, 0xac44);
}
