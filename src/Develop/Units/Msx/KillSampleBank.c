

int sb_ReleaseSampleBank(int);

/* ADDRESS: GOLDDE 0x0040fcf0 */
int KillSampleBank(int* p)
{
	sb_ReleaseSampleBank(*p);
	return 0;
}
