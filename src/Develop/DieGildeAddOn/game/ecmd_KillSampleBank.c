
// ecmd_KillSampleBank — sb_UnloadSampleBank(*arg).

int __cdecl sb_UnloadSampleBank(int);

int __cdecl ecmd_KillSampleBank(int* a)
{
	sb_UnloadSampleBank(*a);
	return 0;
}
