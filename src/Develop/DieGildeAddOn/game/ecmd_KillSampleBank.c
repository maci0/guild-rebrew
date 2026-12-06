
/* ecmd_KillSampleBank -- sb_UnloadSampleBank(*arg). */

int sb_UnloadSampleBank(int);

int ecmd_KillSampleBank(int* a)
{
	sb_UnloadSampleBank(*a);
	return 0;
}
