int sb_ReleaseSampleBank(char* bank_to_release);

int ecmd_KillSampleBank(char** bank_handle)
{
	sb_ReleaseSampleBank(*bank_handle);
	return 0;
}
