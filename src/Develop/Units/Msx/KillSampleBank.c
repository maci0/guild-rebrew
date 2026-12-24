int sb_ReleaseSampleBank(int);

/* ADDRESS: GOLDTL 0x00410ef0 */
/* ADDRESS: GOLDDETL 0x0040fcf0 */
/* ADDRESS: GOLD 0x0040ffe0 */
/* ADDRESS: GOLDDE 0x0040ffe0 */
int KillSampleBank(int* bank_handle)
{
	sb_ReleaseSampleBank(*bank_handle);
	return 0;
}
