void sb_LoadSampleBank(int, int);

/* ADDRESS: GOLDDETL 0x0040fcd0 */
void LoadSampleBank(int* p)
{
	sb_LoadSampleBank(*p, 1);
}
