

void sb_LoadSampleBank(int, int);

/* ADDRESS: GOLDDE 0x0040fcd0 */
void LoadSampleBank(int* p)
{
	sb_LoadSampleBank(*p, 1);
}
