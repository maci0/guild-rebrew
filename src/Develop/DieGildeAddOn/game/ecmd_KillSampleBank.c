int sb_ReleaseSampleBank(char* bank_to_release);

/* ADDRESS: GOLDDE 0x0040ffe0 */
int ecmd_KillSampleBank(char** bank_handle)
{
	sb_ReleaseSampleBank(*bank_handle);
	return 0;
}
