int sb_ReleaseSampleBank(int);

/* ADDRESS: GOLDDETL 0x0040fcf0 */
/* ADDRESS: GOLDTL 0x00410ef0 */
int KillSampleBank(int* bank_handle)
{
	sb_ReleaseSampleBank(*bank_handle);
	return 0;
}
