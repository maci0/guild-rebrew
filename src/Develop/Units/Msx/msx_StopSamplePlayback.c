

int __cdecl msx_FindSampleIndex(int);
typedef void (__stdcall* MSX_STOP_SAMPLE_PROC)(int);

/* Inferred name: validates and stops an allocated sample handle. */
extern int msx_Initialized;
int __cdecl msx_StopSamplePlayback(int key)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleIndex(key) >= 0) {
			(*(MSX_STOP_SAMPLE_PROC*) 0x5eb2f4)(key);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
