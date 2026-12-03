

int __cdecl msx_FindSampleHandleIndex(int);
typedef int (__stdcall* f)(int, int);

extern int msx_Initialized;
int __cdecl msx_SetSampleMsPosition(int sampleHandle, int msPos)
{
	int r = 0;

	if (msx_Initialized != 0) {
		if (msx_FindSampleHandleIndex(sampleHandle) >= 0) {
			(*(f*) 0x006623fc)(sampleHandle, msPos);
		} else {
			r = -1;
		}
	} else {
		r = -1;
	}
	return r;
}
